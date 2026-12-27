#include "engine.hpp"
#include <algorithm>
#include <cmath>

void Engine::inject(uint64_t time,Packet p){
    events.push({time,nextSequence++,std::move(p)});

}
std::vector<uint64_t>Engine::run(){
    std::vector<uint64_t> delivered;
    while (!events.empty())
    {
        Event e = events.top();
        events.pop();
        Packet& p = e.packet;
        if(p.hop == p.path.size()){
            delivered.push_back(e.time);
            continue;
        }
        const Link& link = fabric.links[p.path[p.hop++]];
        uint64_t start = std::max(e.time,freeAt[link.id]);
        uint64_t send = static_cast<uint64_t>(std::ceil(p.bytes*8/link.gbps));
        freeAt[link.id] = start+ send;
        inject(start + send+ link.delay_ns, std::move(p));

    }
    return delivered;
}