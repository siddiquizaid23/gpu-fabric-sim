#pragma once
#include <cstdint>
#include<vector>
#include "traffic.hpp"
#include "engine.hpp"
std::vector<int>ecmpPath(const Fabric& fab, const Flow& f, uint64_t seed);

struct Router{
    virtual ~Router() = default;
    virtual void newStep() {}
    virtual std::vector<int> path (const Fabric& fab, const Flow& f) = 0;
};
struct EcmpRouter : Router{
    uint64_t seed;
    explicit EcmpRouter(uint64_t s) : seed(s) {}
    std::vector<int> path (const Fabric& fab, const Flow& f) override{
        return ecmpPath(fab,f,seed);
    }
};

struct AdaptiveRouter : Router{
    std::vector<uint64_t> load;
    void newStep() override { load.assign(load.size(),0);}
    std::vector<int> path(const Fabric& fab, const Flow& f) override;
};
uint64_t runAllreduce(const Fabric& fab,const std::vector<Flow>& flows,Router& router,
std::vector<LinkStats>* stats = nullptr,std::vector<uint64_t>* fct = nullptr);

uint64_t runAllreduce(const Fabric& fab , const std::vector<Flow>& flows,uint64_t seed,
std::vector<LinkStats>* stats = nullptr);