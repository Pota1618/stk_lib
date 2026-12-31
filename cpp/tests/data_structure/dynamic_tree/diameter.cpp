#include "tests/support/tree/naive.hpp"
#include "stk/data_structure/dynamic_tree/splay_top_tree.hpp"
#include "tests/support/value_generator.hpp"

#include <iostream>

int main() {
    int N = 500;
    
    using Node = stk::diameter_node;
    stk::splay_top_tree<Node> tree(N);
    stk::test::naive_state_tree ntree(N);
    
    stk::test::random_generator rng;
    // using edge_value_type = Node::edge_value_type;
    
    for(int qi = 0; qi < 5000; ++qi) {
        int q = rng.integer(0, 3);
        if(q == 0) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            auto w = rng.integer(0, 100);
            bool linked = ntree.link(u, v, w);
            if(linked) tree.link(u, v, w);
        }
        else if(q == 1) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            bool cut = ntree.cut(u, v);
            if(cut) tree.cut(u, v);
        }
        else {
            int r = rng.integer(0, N);
            auto d0 = tree.diameter(r);
            auto d1 = ntree.diameter(r);
            assert(d0 == d1);
        }
    }
    
    std::cout << "OK : dynamic tree diameter test" << std::endl;
}
