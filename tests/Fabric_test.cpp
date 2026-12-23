#undef NDEBUG // keep asserts in Release builds
#include <cassert>
#include <set>
#include "Fabric.hpp"

int main() {
    Fabric f = makeClos(2, 2, 8);
    assert(f.count(NodeType::Gpu) == 16);
    assert(f.links.size() == 64); // (16 leaf-spine + 16 gpu-leaf) * 2
    for (const Node& n : f.nodes) {
        if (n.type != NodeType::Leaf) continue;
        std::set<int> spines;
        for (int l : n.out)
            if (f.nodes[f.links[l].destination].type == NodeType::Spine) spines.insert(f.links[l].destination);
        assert(spines.size() == 4);
    }
}
