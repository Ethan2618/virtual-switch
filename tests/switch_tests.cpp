#include <gtest/gtest.h>

#include <chrono>

#include "switch.h"


TEST(SwitchTest, UnknownDestination)
{
    Switch mySwitch;

    MacAddress mac1{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    MacAddress mac2{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};

    EthernetFrame frame{
        mac2,
        mac1,
        {0x01, 0x02, 0xFF, 128}
    };

    auto result = mySwitch.processFrame(frame, Port(1));

    EXPECT_EQ(result.decision, ForwardingDecision::FLOOD);
}


TEST(SwitchTest, KnownDestination)
{
    Switch mySwitch;

    MacAddress mac1{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    MacAddress mac2{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};

    EthernetFrame frame1{
        mac2,
        mac1,
        {0x01, 0x02, 0xFF, 128}
    };

    EthernetFrame frame2{
        mac1,
        mac2,
        {0x01, 0x02, 0xFF, 132}
    };

    // Learn CC on port 1.
    mySwitch.processFrame(frame1, Port(1));

    // AA sends to CC from port 2.
    auto result = mySwitch.processFrame(frame2, Port(2));

    EXPECT_EQ(result.decision, ForwardingDecision::FORWARD);
    EXPECT_EQ(result.port, Port(1));
}


TEST(SwitchTest, MacMovement)
{
    Switch mySwitch;

    MacAddress mac1{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    MacAddress mac2{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};

    EthernetFrame frame1{
        mac2,
        mac1,
        {0x01, 0x02, 0xFF, 128}
    };

    EthernetFrame frame2{
        mac1,
        mac2,
        {0x01, 0x02, 0xFF, 132}
    };

    // CC is initially learned on port 1.
    mySwitch.processFrame(frame1, Port(1));

    // AA is learned on port 2.
    mySwitch.processFrame(frame2, Port(2));

    // CC moves to port 3.
    auto result = mySwitch.processFrame(frame1, Port(3));

    // AA is still on port 2.
    EXPECT_EQ(result.decision, ForwardingDecision::FORWARD);
    EXPECT_EQ(result.port, Port(2));
}


TEST(SwitchTest, UpdatedMacLocation)
{
    Switch mySwitch;

    MacAddress mac1{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    MacAddress mac2{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};

    EthernetFrame frame1{
        mac2,
        mac1,
        {0x01, 0x02, 0xFF, 128}
    };

    EthernetFrame frame2{
        mac1,
        mac2,
        {0x01, 0x02, 0xFF, 132}
    };

    // CC starts on port 1.
    mySwitch.processFrame(frame1, Port(1));

    // AA is on port 2.
    mySwitch.processFrame(frame2, Port(2));

    // CC moves to port 3.
    mySwitch.processFrame(frame1, Port(3));

    // AA sends to CC from port 2.
    auto result = mySwitch.processFrame(frame2, Port(2));

    EXPECT_EQ(result.decision, ForwardingDecision::FORWARD);
    EXPECT_EQ(result.port, Port(3));
}


TEST(SwitchTest, SamePortDrop)
{
    Switch mySwitch;

    MacAddress mac1{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    MacAddress mac2{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};

    EthernetFrame frame1{
        mac2,
        mac1,
        {0x01, 0x02, 0xFF, 128}
    };

    EthernetFrame frame2{
        mac1,
        mac2,
        {0x01, 0x02, 0xFF, 132}
    };

    // Learn CC on port 1.
    mySwitch.processFrame(frame1, Port(1));

    // Learn AA on port 2.
    mySwitch.processFrame(frame2, Port(2));

    // CC sends to AA from port 2.
    auto result = mySwitch.processFrame(frame1, Port(2));

    EXPECT_EQ(result.decision, ForwardingDecision::DROP);
}

TEST(SwitchTest, EntryExpiresAtConfiguredTimeout)
{
    using Clock = std::chrono::steady_clock;
    auto current_time = Clock::time_point{};
    Switch mySwitch(std::chrono::seconds(10), [&] { return current_time; });

    const MacAddress source{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    const MacAddress destination{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};
    const EthernetFrame learn_destination{destination, source, {}};
    const EthernetFrame send_to_destination{source, destination, {}};

    mySwitch.processFrame(learn_destination, Port(1));
    current_time += std::chrono::seconds(9);
    EXPECT_EQ(mySwitch.processFrame(send_to_destination, Port(2)).decision,
              ForwardingDecision::FORWARD);

    current_time += std::chrono::seconds(1);
    EXPECT_EQ(mySwitch.processFrame(send_to_destination, Port(2)).decision,
              ForwardingDecision::FLOOD);
}

TEST(SwitchTest, LearningSourceRefreshesLastSeenTime)
{
    using Clock = std::chrono::steady_clock;
    auto current_time = Clock::time_point{};
    Switch mySwitch(std::chrono::seconds(10), [&] { return current_time; });

    const MacAddress source{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    const MacAddress destination{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};
    const EthernetFrame learn_destination{destination, source, {}};
    const EthernetFrame refresh_source{source, destination, {}};
    const MacAddress other_source{{0x11, 0x11, 0x11, 0x11, 0x11, 0x11}};
    const EthernetFrame send_to_source{other_source, source, {}};

    mySwitch.processFrame(learn_destination, Port(1));
    current_time += std::chrono::seconds(8);
    mySwitch.processFrame(refresh_source, Port(2));
    current_time += std::chrono::seconds(8);

    const auto result = mySwitch.processFrame(send_to_source, Port(3));
    EXPECT_EQ(result.decision,
              ForwardingDecision::FORWARD);
    EXPECT_EQ(result.port, Port(2));
}

TEST(SwitchTest, DefaultAgingTimeoutIs300Seconds)
{
    using Clock = std::chrono::steady_clock;
    auto current_time = Clock::time_point{};
    Switch mySwitch([&] { return current_time; });

    const MacAddress source{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    const MacAddress destination{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};
    const EthernetFrame learn_destination{destination, source, {}};
    const EthernetFrame send_to_destination{source, destination, {}};

    mySwitch.processFrame(learn_destination, Port(1));
    current_time += std::chrono::seconds(299);
    EXPECT_EQ(mySwitch.processFrame(send_to_destination, Port(2)).decision,
              ForwardingDecision::FORWARD);

    current_time += std::chrono::seconds(1);
    EXPECT_EQ(mySwitch.processFrame(send_to_destination, Port(2)).decision,
              ForwardingDecision::FLOOD);
}

TEST(SwitchTest, ZeroSecondTimeoutExpiresEntriesOnNextFrame)
{
    using Clock = std::chrono::steady_clock;
    auto current_time = Clock::time_point{};
    Switch mySwitch(std::chrono::seconds(0), [&] { return current_time; });

    const MacAddress source{{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA}};
    const MacAddress destination{{0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}};
    const EthernetFrame learn_destination{destination, source, {}};
    const EthernetFrame send_to_destination{source, destination, {}};

    mySwitch.processFrame(learn_destination, Port(1));
    EXPECT_EQ(mySwitch.processFrame(send_to_destination, Port(2)).decision,
              ForwardingDecision::FLOOD);
}
