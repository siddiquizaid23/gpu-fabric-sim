#include <iostream>
#include "traffic.hpp"
#include "routing.hpp"

int main() {
    Fabric f = makeClos(4, 4, 4);
    std::cout << "GPUs: " << f.count(NodeType::Gpu)
              << "\nLeaves: " << f.count(NodeType::Leaf)
              << "\nSpines: " << f.count(NodeType::Spine)
              << "\nDirected links: " << f.links.size() << '\n';
    auto flows = ringAllReduce(ringOrder(f, 4), 16 * 1024 * 1024);
    std::cout << "Flows: " << flows.size() << "\n";
    for (uint64_t seed = 1; seed <= 5; ++seed) {
    double time_us = runAllreduce(f, flows, seed) / 1000.0;
    std::cout << "seed " << seed << ": " << time_us << " us\n";
}
}
