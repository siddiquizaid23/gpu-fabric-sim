#pragma once
#include <cstdint>
#include<vector>
#include "traffic.hpp"
std::vector<int>ecmpPath(const Fabric& fab, const Flow& f, uint64_t seed);

uint64_t runAllreduce(const Fabric& fab , const std::vector<Flow>& flows,uint64_t seed);