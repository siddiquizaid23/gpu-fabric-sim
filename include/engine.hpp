#pragma once
#include <cstdint>
#include <functional>
#include <queue>
#include <vector>
#include "fabric.hpp"

struct Packet
{
    uint64_t bytes;
    std::vector<int> path;
    size_t hop =0;
};
struct Event
{
    uint64_t time ,seq;
    Packet packet;
    bool operator>(const Event& o)const{
        return time != o.time ? time > o.time : seq > o.seq;
    }
};
class Engine {
    public:
    explicit Engine(const Fabric& f) : fabric(f), freeAt(f.links.size(),0){}
    void inject(uint64_t time,Packet p);
    std::vector<uint64_t> run();
    private:
    const Fabric& fabric;
    std::vector<uint64_t> freeAt;
    std::priority_queue<Event, std::vector<Event>,std::greater<Event>> events;
    uint64_t nextSequence = 0;

};  
