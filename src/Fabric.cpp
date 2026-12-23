#include "Fabric.hpp"
int Fabric::addNode(NodeType type){
    int id = static_cast<int>(nodes.size());
    nodes.push_back({id,type,{}});
    return id;

}
void Fabric::connect(int a , int b){
    for(int pass =0 ; pass < 2;++pass){
        int source = pass ? b :a ,destination = pass ? a : b ;
        int id = static_cast<int>(links.size());
        links.push_back({id,source,destination,100.0,500,1024*1024});
        nodes[source].out.push_back(id);
    }
}
int Fabric::count(NodeType type)const {
    int n = 0;
    for(const Node& node : nodes) n += node.type == type;
    return n;
}
Fabric makeClos(int leaves,int spines,int gpusPerLeaf){
    Fabric f;
    std::vector<int> spineIds;
    for(int s = 0; s< spines ;++s) 
    spineIds.push_back(f.addNode(NodeType::Spine));
    for(int l = 0 ; l < leaves ; ++l){
        int leaf = f.addNode(NodeType::Leaf);
        for(int s : spineIds) f.connect(leaf,s);
        for(int g = 0 ; g < gpusPerLeaf;++g)
        f.connect(f.addNode(NodeType::Gpu),leaf);
    
    }
    return f;
}