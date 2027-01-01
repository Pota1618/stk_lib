#include "stk/data_structure/dynamic_tree/splay_top_tree.hpp"
#include "tests/support/tree/naive.hpp"
#include "tests/support/value_generator.hpp"

#include <iostream>

int main() {
    using namespace std;
    constexpr int N = 64;
    stk::splay_top_tree<stk::path_sum_node> tree(N);
    stk::test::naive_state_tree<> ntree(N);
    
    stk::test::random_generator rng;
    // using edge_value_type = Node::edge_value_type;
    
    auto add_path = [&](int u, int v, std::int64_t delta) {
        tree.path_add(u, v, delta);
        for (int x : ntree.path(u, v)) ntree.add(x, delta);
    };
    
    for(int qi = 0; qi < 10000; ++qi) {
        int q = rng.integer(0, 4);
        if(q == 0) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            bool linked = ntree.link(u, v);
            if(linked) tree.link(u, v);
        }
        else if(q == 1) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            bool cut = ntree.cut(u, v);
            if(cut) tree.cut(u, v);
        }
        else if(q == 2) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            auto w = rng.integer(0, 100);
            if(!tree.connected(u, v)) continue;
            add_path(u, v, w);
        }
        else if(q == 3) {
            int u = rng.integer(0, N);
            int v = rng.integer(0, N);
            if(!tree.connected(u, v)) continue;
            auto res_a = tree.path_sum(u, v);
            auto res_b = ntree.path_sum(u, v);
            assert(res_a == res_b);
        }
    }
}
