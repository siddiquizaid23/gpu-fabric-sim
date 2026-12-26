#include <iostream>
#include "Traffic.hpp"

int main() {
    Fabric f = makeClos(4, 4, 4);
    std::cout << "GPUs: " << f.count(NodeType::Gpu)
              << "\nLeaves: " << f.count(NodeType::Leaf)
              << "\nSpines: " << f.count(NodeType::Spine)
              << "\nDirected links: " << f.links.size() << '\n';
    auto flows = ringAllReduce(ringOrder(f, 4), 16 * 1024 * 1024);
    std::cout << "Flows: " << flows.size() << "\n";
}
