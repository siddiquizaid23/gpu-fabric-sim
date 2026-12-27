#pragma once 
#include<cstdint>
#include<vector>
#include "fabric.hpp"

struct Flow
{
    int step , source ,destination;
    uint64_t bytes;

};
std::vector<int> ringOrder(const Fabric& f, int leaves);
std::vector<Flow> ringAllReduce(const std::vector<int>& ring, uint64_t meassageBytes);