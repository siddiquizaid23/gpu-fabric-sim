#undef NDEBUG // keep asserts in Release builds
#include <cassert>
#include <set>
#include "fabric.hpp"

int main() {
    Fabric f = makeClos(4, 4, 4);
    assert(f.count(NodeType::Gpu) == 16);
    assert(f.links.size() == 64);
    for (const Node& n : f.nodes) {
        if (n.type != NodeType::Leaf) continue;
        std::set<int> spines;
        for (int l : n.out)
            if (f.nodes[f.links[l].destination].type == NodeType::Spine) spines.insert(f.links[l].destination);
        assert(spines.size() == 4);
    }
}
