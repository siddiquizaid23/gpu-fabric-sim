#undef NDEBUG
#include <cassert>
#include "routing.hpp"

int main() {
    Fabric f = makeClos(4, 4, 4);
    auto flows = ringAllReduce(ringOrder(f, 4), 16 * 1024 * 1024);
    for (const Flow& x : flows) {
        auto p = ecmpPath(f, x, 1);
        assert(p.size() == 4);
        assert(f.links[p.front()].source == x.source && f.links[p.back()].destination == x.destination);
        for (size_t h = 1; h < p.size(); ++h)
            assert(f.links[p[h - 1]].destination == f.links[p[h]].source);
    }
    AdaptiveRouter adaptive;
        std::vector<LinkStats> a;
        assert(runAllreduce(f,flows,adaptive,&a)< runAllreduce(f,flows,3));
        for(const Link& l : f.links)
        if( f.nodes[l.source].type != NodeType::Gpu) 
        assert(a[l.id].timesCongested == 0);
    assert(runAllreduce(f, flows, 1) == runAllreduce(f, flows, 1));
}