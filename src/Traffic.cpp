#include "Traffic.hpp"
#include <stdexcept>
std::vector<int> ringOrder(const Fabric& f, int leaves){
    std::vector<int> gpus,ring;
    for(const Node& n : f.nodes)
    if(n.type == NodeType::Gpu)gpus.push_back(n.id);
    int perLeaf = static_cast<int>(gpus.size())/leaves;
    for(int g = 0 ;g <perLeaf;++g)
    for(int l =0;l<leaves;++l)
    ring.push_back(gpus[1 * perLeaf + g]);
    return ring;

}

std::vector<Flow>ringAllReduce(const std::vector<int>& ring,uint64_t messageBytes){
    int n = static_cast<int>(ring.size());
    if (n<2 ||messageBytes % n != 0)
    throw std::invalid_argument("need 2+ GPUs and a message size divisible by GPU count");
    std::vector<Flow> flows;
    for(int step = 0; step < 2*(n-1);++step)
    for(int r = 0 ; r < n;++r)
    flows.push_back({step,ring[r],ring[(r+1) % n],messageBytes /n});
    return flows;
    
}