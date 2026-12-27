#undef NDEBUG
#include <cassert>
#include <iostream>
#include "engine.hpp"
int linkId(const Fabric& f,int a ,int b){
    for (int l : f.nodes[a].out)
    if(f.links[l].destination == b) return l;
    assert(false && "no such link");
    return -1;
    
}
int main(){
    Fabric f = makeClos(4,4,4);
    std::vector<int> path{
        linkId(f,5,4),linkId(f,4,0),linkId(f,0,9),linkId(f,9,10)};
    Engine engine(f);
    engine.inject(0,{4096,path});
    engine.inject(0,{4096,path});
    auto t = engine.run();
    assert(t.size() == 2);
    std::cout << t[0] << ' ' << t[1] << '\n';
    assert(t[0] == 3312);
    assert(t[1] == 3640);

}