#pragma once

#include <vector>

namespace stk::test {

struct naive_tree {
    std::vector<int> par;

    explicit naive_tree(int n) : par(n, -1) {}

    int root(int v) const {
        while (par[v] != -1) v = par[v];
        return v;
    }

    void reroot(int v) {
        int p = -1;
        while (v != -1) {
            int next = par[v];
            par[v] = p;
            p = v;
            v = next;
        }
    }

    bool connected(int u, int v) const {
        return root(u) == root(v);
    }

    bool link(int u, int v) {
        if (connected(u, v)) return false;
        reroot(u);
        par[u] = v;
        return true;
    }

    bool cut(int u, int v) {
        if (par[v] == u) std::swap(u, v);
        if (par[u] != v) return false;
        par[u] = -1;
        return true;
    }
};

} // namespace stk::test
