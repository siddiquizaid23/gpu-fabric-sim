#include <algorithm>
#include <cstdio>
#include "routing.hpp"

// nearest-rank percentile of sorted values, in microseconds
double pct(const std::vector<uint64_t>& v, int p) {
    return v[(v.size() * p + 99) / 100 - 1] / 1000.0;
}

int main() {
    Fabric f = makeClos(4, 4, 4);
    auto ring = ringOrder(f, 4);
    const int seeds = 10;
    std::printf("%-6s %-9s %10s %10s %12s\n", "MB", "router", "p50 us", "p99 us", "total us");
    for (uint64_t mb : {4, 16, 64}) {
        auto flows = ringAllReduce(ring, mb * 1024 * 1024);
        for (bool adaptive : {false, true}) {
            std::vector<uint64_t> fct;
            uint64_t total = 0;
            for (int seed = 1; seed <= seeds; ++seed) {
                EcmpRouter e(seed);
                AdaptiveRouter a;
                Router& r = adaptive ? static_cast<Router&>(a) : e;
                total += runAllreduce(f, flows, r, nullptr, &fct);
            }
            std::sort(fct.begin(), fct.end());
            std::printf("%-6d %-9s %10.1f %10.1f %12.1f\n", static_cast<int>(mb),
                        adaptive ? "adaptive" : "ecmp", pct(fct, 50), pct(fct, 99),
                        total / 1000.0 / seeds);
        }
    }
}