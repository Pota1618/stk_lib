#include "stk/data_structure/dynamic_tree/splay_top_tree.hpp"
#include "tests/support/tree/naive.hpp"
#include "tests/support/random.hpp"

#include <cassert>
#include <iostream>

int main() {
    int n = 500;
    stk::splay_top_tree<stk::splay_top_tree_node> tree(n);
    stk::test::naive_tree ntree(n);
    
    stk::test::random_generator rng;

    for(int qi = 0; qi < 10000; ++qi) {
        int q = rng.integer(0, 3);
        if(q == 0) {
            int u = rng.integer(0, n);
            int v = rng.integer(0, n);
            bool res_b = ntree.connected(u, v);
            bool res_a = tree.connected(u, v);
            assert(res_a == res_b);
        }
        else if(q == 1) {
            int u = rng.integer(0, n);
            int v = rng.integer(0, n);
            bool linked = ntree.link(u, v);
            if(linked) tree.link(u, v);
        }
        else if(q == 2) {
            int u = rng.integer(0, n);
            int v = rng.integer(0, n);
            tree.cut(u, v);
            ntree.cut(u, v);
        }
    }
    
    std::cout << "OK\n";
}
