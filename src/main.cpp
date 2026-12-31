#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include "routing.hpp"

std::string name(const Fabric& f, int id) {
    const char* kind[] = {"gpu", "leaf", "spine"};
    return kind[static_cast<int>(f.nodes[id].type)] + std::to_string(id);
}
void writeCsv(const Fabric& f, const std::vector<LinkStats>& stats, const char* file) {
    std::ofstream csv(file);
    csv << "time_us,src,dst,utilization\n";
    for (const Link& l : f.links)
        for (size_t w = 0; w < stats[l.id].windowBytes.size(); ++w)
            csv << w * kWindowNs / 1000 << ',' << name(f, l.source) << ',' << name(f, l.destination) << ','
                << stats[l.id].windowBytes[w] * 8 / (l.gbps * kWindowNs) << '\n';
}

int main(int argc, char** argv) {
    uint64_t seed = argc > 1 ? std::stoull(argv[1]) : 1;
    Fabric f = makeClos(4, 4, 4);
    auto flows = ringAllReduce(ringOrder(f, 4), 16 * 1024 * 1024);

    std::vector<LinkStats> stats, adaptiveStats;
    uint64_t ns = runAllreduce(f, flows, seed, &stats);
    std::cout << "seed " << seed << ": " << ns / 1000.0 << " us\n";

    // which flows share a leaf-to-spine link (same paths in every step)
   AdaptiveRouter adaptive;
std::cout << "adaptive: "<< runAllreduce(f, flows, adaptive, &adaptiveStats) / 1000.0   << " us\n";
    std::map<int, std::vector<Flow>> uplinks;
    for (const Flow& x : flows)
        if (x.step == 0) uplinks[ecmpPath(f, x, seed)[1]].push_back(x);
    for (const auto& [id, shared] : uplinks) {
        if (shared.size() < 2) continue;
        const Link& l = f.links[id];
        std::cout << name(f, l.source) << " -> " << name(f, l.destination)
                  << " peak queue " << stats[id].peakQueue / 1024 << " KB, overflows "
                  << stats[id].timesCongested << ", flows:";
        for (const Flow& x : shared)
            std::cout << ' ' << name(f, x.source) << "->" << name(f, x.destination);
        std::cout << '\n';
    }

        writeCsv(f, stats, "ecmp.csv");
     writeCsv(f, adaptiveStats, "adaptive.csv");
}