#include "routing.hpp"
#include <algorithm>
#include <stdexcept>
#include "engine.hpp"


namespace {
uint64_t mix(uint64_t x) { // splitmix64: same result on every machine
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
int linkId(const Fabric& fab,int a , int b){
    for(int l : fab.nodes[a].out)
    if(fab.links[l].destination == b) return l;
    throw std::logic_error("no such link");
}
int leafOf(const Fabric& fab,int gpu)
    {return fab.links[fab.nodes[gpu].out[0]].destination;}
}
std::vector<int> ecmpPath(const Fabric& fab, const Flow& f,uint64_t seed){
    int a = leafOf(fab,f.source),b = leafOf(fab,f.destination);
    if(a==b) return 
        {linkId(fab,f.source,a), linkId(fab,a,f.destination)};
    std::vector<int> spines;
    for(int l : fab.nodes[a].out)
    if(fab.nodes[fab.links[l].destination].type == NodeType::Spine)
      spines.push_back(fab.links[l].destination);
      int s = spines[mix(mix(mix(seed)^ f.source) ^ f.destination) % spines.size()];
      return {
        linkId(fab,f.source,a), linkId(fab,a,s),linkId(fab,s,b),linkId(fab,b,f.destination)
      };

     
}
uint64_t runAllreduce(const Fabric& fab, const std::vector<Flow>& flows,uint64_t seed,std::vector<LinkStats>* stats){
    const uint64_t mtu = 4096;
    Engine engine(fab);

    uint64_t now = 0;
    size_t i =0 ;
    while (i < flows.size())
    {
        int step = flows[i].step;
        for(; i < flows.size() && flows[i].step == step;++i){
            auto path = ecmpPath(fab,flows[i],seed);
            for(uint64_t sent = 0; sent < flows[i].bytes;sent+=mtu)
            engine.inject(now,{std::min(mtu,flows[i].bytes - sent),path});

        }
        for(uint64_t t: engine.run()) now = std::max(now,t);
    }
    if(stats) *stats = engine.stats;
    return now;
}


