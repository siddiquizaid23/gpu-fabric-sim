#include "routing.hpp"
#include <algorithm>
#include <stdexcept>

namespace {
uint64_t mix(uint64_t x) { // splitmix64: same result on every machine
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

int linkId(const Fabric& fab, int a, int b) {
    for (int l : fab.nodes[a].out)
        if (fab.links[l].destination == b) return l;
    throw std::logic_error("no such link");
}

int leafOf(const Fabric& fab, int gpu) { return fab.links[fab.nodes[gpu].out[0]].destination; }

std::vector<int> spinesOf(const Fabric& fab, int leaf) {
    std::vector<int> spines;
    for (int l : fab.nodes[leaf].out)
        if (fab.nodes[fab.links[l].destination].type == NodeType::Spine)
            spines.push_back(fab.links[l].destination);
    return spines;
}

std::vector<int> pathVia(const Fabric& fab, const Flow& f, int s) {
    int a = leafOf(fab, f.source), b = leafOf(fab, f.destination);
    return {linkId(fab, f.source, a), linkId(fab, a, s), linkId(fab, s, b), linkId(fab, b, f.destination)};
}
}

std::vector<int> ecmpPath(const Fabric& fab, const Flow& f, uint64_t seed) {
    int a = leafOf(fab, f.source);
    if (a == leafOf(fab, f.destination)) return {linkId(fab, f.source, a), linkId(fab, a, f.destination)};
    auto spines = spinesOf(fab, a);
    return pathVia(fab, f, spines[mix(mix(mix(seed) ^ f.source) ^ f.destination) % spines.size()]);
}

std::vector<int> AdaptiveRouter::path(const Fabric& fab, const Flow& f) {
    int a = leafOf(fab, f.source);
    if (a == leafOf(fab, f.destination)) return {linkId(fab, f.source, a), linkId(fab, a, f.destination)};
    load.resize(fab.links.size(), 0);
    std::vector<int> best;
    uint64_t bestLoad = UINT64_MAX;
    for (int s : spinesOf(fab, a)) {
        auto p = pathVia(fab, f, s);
        uint64_t busiest = std::max(load[p[1]], load[p[2]]); // uplink, downlink
        if (busiest < bestLoad) { bestLoad = busiest; best = p; }
    }
    load[best[1]] += f.bytes;
    load[best[2]] += f.bytes;
    return best;
}

uint64_t runAllreduce(const Fabric& fab, const std::vector<Flow>& flows, Router& router,
                      std::vector<LinkStats>* stats,std::vector<uint64_t>* fct) {
    const uint64_t mtu = 4096;
    Engine engine(fab);
    uint64_t now = 0;
    size_t i = 0;
    while (i < flows.size()) {
        int step = flows[i].step;
        router.newStep();
        size_t first = i;
        uint64_t start = now;
        for (; i < flows.size() && flows[i].step == step; ++i) {
            auto path = router.path(fab, flows[i]);
            for (uint64_t sent = 0; sent < flows[i].bytes; sent += mtu)
                engine.inject(now, {std::min(mtu, flows[i].bytes - sent), path,0,i});
        }
        for (uint64_t t : engine.run()) now = std::max(now, t); // barrier
        if(fct) for(size_t k =  first; k < i;++k) fct ->push_back(engine.flowDone[k] - start);
    }
    if (stats) *stats = engine.stats;
    return now;
}

uint64_t runAllreduce(const Fabric& fab, const std::vector<Flow>& flows, uint64_t seed,
                      std::vector<LinkStats>* stats) {
    EcmpRouter router(seed);
    return runAllreduce(fab, flows, router, stats);
}