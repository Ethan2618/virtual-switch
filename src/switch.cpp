#include "switch.h"

#include <utility>


Switch::Switch()
    : Switch(std::chrono::seconds(300))
{
}

Switch::Switch(ClockFunction now)
    : Switch(std::chrono::seconds(300), std::move(now))
{
}

Switch::Switch(std::chrono::seconds aging_timeout,
               ClockFunction now)
    : aging_timeout(aging_timeout), now(std::move(now))
{
}

std::ostream& operator<<(std::ostream& os, const ForwardingResult& result){
        switch(result.decision) {
            case ForwardingDecision::DROP:       os << "DROP" << std::endl;
                                                 break;
            case ForwardingDecision::FLOOD:      os << "FLOOD" << std::endl;
                                                 break;
            case ForwardingDecision::FORWARD:    os << "FORWARD TO " << static_cast<int>(result.port) << std::endl;    
                                                 break;

        }
        return os;
    }

ForwardingResult Switch::processFrame(const EthernetFrame& frame, Port incoming_port){
    const auto current_time = now();
    for (auto entry = fdb.begin(); entry != fdb.end();) {
        if (current_time - entry->second.last_seen >= aging_timeout) {
            entry = fdb.erase(entry);
        } else {
            ++entry;
        }
    }

    fdb[frame.source] = {incoming_port, current_time};
    auto port_to_forward = fdb.find(frame.destination);
    if(port_to_forward == fdb.end()){
        return {ForwardingDecision::FLOOD, 0};  //change later to std::optional
    } else if(port_to_forward->second.port == incoming_port){
        return {ForwardingDecision::DROP, 0};   //change later to std::optional
    } else {
        return {ForwardingDecision::FORWARD, port_to_forward->second.port};
    }
}
