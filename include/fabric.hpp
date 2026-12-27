#pragma once
#include <cstdint>
#include<vector>

enum class NodeType { Gpu,Leaf,Spine};
struct Node
{
    int id;
    NodeType type;
    std::vector<int> out;
};
struct Link {
    int id,source,destination;
    double gbps;
    uint64_t delay_ns;
    uint64_t queue_bytes;
};
struct Fabric
{
    std::vector<Node>nodes;
    std::vector<Link> links;
    int addNode(NodeType type);
    void connect(int a ,int b);
    int count(NodeType type) const;

};
Fabric makeClos(int leaves,int spines,int gpusPerLeaf);