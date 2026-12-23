#include <iostream>
#include "Fabric.hpp"

int main() {
    Fabric f = makeClos(2, 2,8);
    std::cout << "GPUs: " << f.count(NodeType::Gpu)
              << "\nLeaves: " << f.count(NodeType::Leaf)
              << "\nSpines: " << f.count(NodeType::Spine)
              << "\nDirected links: " << f.links.size() << '\n';
}
