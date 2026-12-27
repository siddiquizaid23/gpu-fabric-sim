#undef NDEBUG
#include <cassert>
#include "traffic.hpp"

int main() {
    Fabric f = makeClos(4, 4, 4);
    auto ring = ringOrder(f, 4);
    assert(ring.size() == 16);
    for (int r = 0; r < 16; ++r) { // every hop must cross leaves
        int a = f.links[f.nodes[ring[r]].out[0]].destination;
        int b = f.links[f.nodes[ring[(r + 1) % 16]].out[0]].destination;
        assert(a != b);
    }
    const uint64_t m = 16 * 1024 * 1024;
    uint64_t total = 0;
    for (const Flow& x : ringAllReduce(ring, m)) total += x.bytes;
    assert(total == 2 * 15 * m);
}
