#pragma once

#include "frame.h"
#include <chrono>
#include <functional>
#include <iostream>
#include <unordered_map>

using Port = uint8_t;

enum class ForwardingDecision {DROP, FLOOD, FORWARD};

struct ForwardingResult{
    ForwardingDecision decision;
    Port port;    //later std::optionnal
};

std::ostream& operator<<(std::ostream& os, const ForwardingResult& result);

class Switch
{
    public:
    using Clock = std::chrono::steady_clock;
    using ClockFunction = std::function<Clock::time_point()>;

    private:
    struct FdbEntry
    {
        Port port;
        Clock::time_point last_seen;
    };

    std::unordered_map<MacAddress, FdbEntry, MACHash> fdb;
    std::chrono::seconds aging_timeout;
    ClockFunction now;

    public:
    // A zero-second timeout expires entries at the start of every processFrame call.
    Switch();
    explicit Switch(ClockFunction now);
    explicit Switch(std::chrono::seconds aging_timeout, ClockFunction now = [] { return Clock::now(); });

    ForwardingResult processFrame(const EthernetFrame& frame, Port incoming_port);


};
