#pragma once

#include <cassert>
#include <cstdint>
#include <map>
#include <utility>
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

template <class Vertex = std::int64_t, class Edge = std::int64_t>
class naive_state_tree {
    naive_tree tree;
    struct slot { Vertex value{}; };
    std::vector<slot> vertices;
    std::map<std::pair<int, int>, Edge> edges;

    // reroot しても無向辺のキーは変わらない。
    static std::pair<int, int> key(int u, int v) {
        if (u > v) std::swap(u, v);
        return {u, v};
    }

public:
    using vertex_value_type = Vertex;
    using edge_value_type = Edge;

    explicit naive_state_tree(int n) : tree(n), vertices(n) {}

    int root(int v) const { return tree.root(v); }
    void reroot(int v) { tree.reroot(v); }
    bool connected(int u, int v) const { return tree.connected(u, v); }

    bool link(int u, int v, Edge value = {}) {
        if (connected(u, v)) return false;
        edges.emplace(key(u, v), std::move(value));
        return tree.link(u, v);
    }

    bool cut(int u, int v) {
        if (!tree.cut(u, v)) return false;
        edges.erase(key(u, v));
        return true;
    }

    Vertex& vertex(int v) { return vertices[v].value; }
    const Vertex& vertex(int v) const { return vertices[v].value; }
    Edge& edge(int u, int v) { return edges.at(key(u, v)); }
    const Edge& edge(int u, int v) const { return edges.at(key(u, v)); }

    void set(int v, Vertex value) { vertex(v) = std::move(value); }
    void add(int v, const Vertex& delta) { vertex(v) += delta; }
    void set_edge(int u, int v, Edge value) { edge(u, v) = std::move(value); }
    
    // s が属する木の直径
    int64_t diameter(int s) {
        auto farthest = [&](int s) {
            std::vector<int64_t> dist(vertices.size());
            int t = s;

            for (auto [v, p] : subtree(s, s)) {
                if (p == -1) continue;
                dist[v] = dist[p] + edge(p, v);
                if (dist[t] < dist[v]) t = v;
            }

            return std::pair{t, dist[t]};
        };

        auto [u, d] = farthest(s);
        auto [v, ans] = farthest(u);
        return ans;
    }

    // 両端を含む u -> v。親配列のコピーだけを反転する。
    std::vector<int> path(int u, int v) const {
        assert(connected(u, v));
        auto t = tree;
        t.reroot(v);
        std::vector<int> result;
        for (int x = u; x != -1; x = t.par[x]) result.push_back(x);
        return result;
    }

    // r を根とした v 以下を親から子の順に列挙する。
    // 各要素は (頂点, 親)。v の親は部分木の外なので -1 とする。
    std::vector<std::pair<int, int>> subtree(int r, int v) const {
        assert(connected(r, v));
        auto t = tree;
        t.reroot(r);
        std::vector<std::vector<int>> children(vertices.size());
        for (int x = 0; x < int(vertices.size()); ++x) {
            if (t.par[x] != -1) children[t.par[x]].push_back(x);
        }
        std::vector<std::pair<int, int>> result{{v, -1}};
        for (std::size_t i = 0; i < result.size(); ++i) {
            int x = result[i].first;
            for (int y : children[x]) result.emplace_back(y, x);
        }
        return result;
    }

    // fv(acc, 頂点, 頂点値), fe(acc, 出発点, 到着点, 辺値) が acc を更新する。
    template <class T, class FV, class FE>
    T path_query(int u, int v, T acc, FV fv, FE fe) const {
        int p = -1;
        for (int x : path(u, v)) {
            if (p != -1) fe(acc, p, x, edge(p, x));
            fv(acc, x, vertex(x));
            p = x;
        }
        return acc;
    }

    // function vertex, function edge を与える
    template <class T, class FV, class FE>
    T subtree_query(int r, int v, T acc, FV fv, FE fe) const {
        for (auto [x, p] : subtree(r, v)) {
            if (p != -1) fe(acc, p, x, edge(p, x));
            fv(acc, x, vertex(x));
        }
        return acc;
    }

    // sum は頂点値のみ。
    Vertex path_sum(int u, int v) const {
        Vertex sum{};
        for (int x : path(u, v)) sum += vertex(x);
        return sum;
    }

    Vertex subtree_sum(int r, int v) const {
        Vertex sum{};
        for (auto [x, p] : subtree(r, v)) sum += vertex(x);
        return sum;
    }

    // splay_top_tree::path_prod と同じく後から訪れた頂点を左に置く。
    template <class M>
    Vertex path_prod(int u, int v) const {
        auto xs = path(u, v);
        Vertex result = vertex(u);
        for (std::size_t i = 1; i < xs.size(); ++i)
            result = M::op(vertex(xs[i]), result);
        return result;
    }
};


} // namespace stk::test
