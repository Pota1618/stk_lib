#include "stk/data_structure/dynamic_tree/splay_top_tree.hpp"
#include "stk/math/modint.hpp"
#include "stk/math/algebraic_structures.hpp"
#include "tests/support/tree/naive.hpp"
#include "tests/support/value_generator.hpp"

#include <cassert>
#include <iostream>

int main() {
    using M = stk::affine_monoid<stk::modint998244353>;
    using T = M::value_type;
    constexpr int N = 64;

    stk::splay_top_tree<stk::path_prod_node<M>> tree(N);
    stk::test::naive_state_tree<T> ntree(N);

    stk::test::random_generator rng(0);
    stk::test::value_generator<T> gen;

    auto assign = [&](int v) {
        auto f = gen(rng);
        tree.set(v, f);
        ntree.set(v, f);
    };

    for (int v = 0; v < N; ++v) assign(v);

    for (int qi = 0; qi < 10000; ++qi) {
        int q = rng.integer(0, 4);
        int u = rng.integer(0, N);
        int v = rng.integer(0, N);

        if (q == 0) {
            if (ntree.link(u, v)) tree.link(u, v);
        }
        else if (q == 1) {
            if (!ntree.connected(u, v) || u == v) continue;

            auto path = ntree.path(u, v);
            int i = rng.integer(0, int(path.size()) - 1);
            int a = path[i], b = path[i + 1];

            bool cut = tree.cut(a, b);
            bool expected = ntree.cut(a, b);
            assert(cut && expected);
        }
        else if (q == 2) {
            assign(u);
        }
        else {
            if (!ntree.connected(u, v)) continue;

            assert(tree.path_prod(u, v) == ntree.path_prod<M>(u, v));
            assert(tree.path_prod(v, u) == ntree.path_prod<M>(v, u));
        }
    }

    std::cout << "OK\n";
}
