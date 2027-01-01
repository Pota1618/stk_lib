#pragma once

#include <cstdint>
#include <algorithm>
#include <cassert>

#include "splay_top_tree_node.hpp"

namespace stk {

template <class Node>
class splay_top_tree {
public:
    using node_type = Node;
    using node_ptr_type = node_type::node_ptr_type;

    using vertex_value_type = node_type::vertex_value_type;
    using vertex_type = top_tree_vertex<vertex_value_type>;
    using edge_value_type = node_type::edge_value_type;
    using edge_type = top_tree_edge<edge_value_type>;

    using vertex_ptr_type = edge_type::vertex_ptr_type;
    using edge_ptr_type = edge_type::edge_ptr_type;

    using allocator_type = internal::pool_allocator<node_type>;
    using edge_allocator_type = internal::pool_allocator<edge_type>;

    std::vector<vertex_type> vertices;
    edge_allocator_type edges;
    allocator_type pool;
private:
    std::vector<node_ptr_type> path;
    
public:
    explicit splay_top_tree(int n) : vertices(n) {}

    edge_ptr_type link(vertex_ptr_type u, vertex_ptr_type v, edge_value_type value = node_type::default_edge_value) {
        assert(!connected(u, v));
        
        // Expose endpoints
        auto tu = expose(u);
        if (tu != 0 && has_left_boundary(tu)) {
            pool[tu].flip();
        }
        vertices[u].exposed = false;

        auto tv = expose(v);
        if (tv != 0 && has_right_boundary(tv)) {
            pool[tv].flip();
        }
        vertices[v].exposed = false;

        // Create edge
        auto e = edges.allocate();
        edges[e].value = std::move(value);
        edges[e].endpoints[0] = u;
        edges[e].endpoints[1] = v;
        insert_edge(e);

        // Create leaf
        auto t = pool.allocate();
        pool[t].edge = e;
        pool[t].cluster.boundary_count = (tu != 0) + (tv != 0);
        update(t);  // 追加
        edges[e].leaf = t;

        // Join clusters
        if (tu != 0) {
            t = join(tu, t, tv != 0, u);
        }

        if (tv != 0) {
            t = join(t, tv, 0, v);
        }

        return e;
    }
    
    void cut(edge_ptr_type e) {
        auto u = edges[e].endpoints[0];
        auto v = edges[e].endpoints[1];
        auto x = edges[e].leaf;

        // Move the leaf close to the root
        full_splay(x);
        
        // 解放するノードの遅延作用をすべて伝播する
        push_path(x);

        // Remove the leaf and its ancestors
        delete_all_ancestors(x);

        // Remove the edge from the underlying forest
        erase_edge(e);
        edges.free(e);

        // Restore boundary information
        vertices[u].exposed = true;
        vertices[v].exposed = true;

        deexpose(u);
        deexpose(v);
    }
    
    bool cut(vertex_ptr_type u, vertex_ptr_type v) {
        auto e = find_edge(u, v);
        if (e == 0) return false;

        cut(e);
        return true;
    }
    
    bool connected(vertex_ptr_type u, vertex_ptr_type v) {
        if (u == v) return true;

        if (vertices[u].isolated() || vertices[v].isolated()) {
            return false;
        }

        auto ru = find_root(u);
        auto rv = find_root(v);

        return ru == rv;
    }
    
    std::int64_t distance(vertex_ptr_type u, vertex_ptr_type v) {
        if (u == v) return 0;
        if (!connected(u, v)) return -1;

        expose(u);
        auto root = expose(v);

        auto ans = pool[root].cluster.distance;

        deexpose(v);
        deexpose(u);

        return ans;
    }
    
private:
    void push(node_ptr_type x) {
        auto& node = pool[x];

        // 葉
        if (node.is_leaf()) {
            if constexpr (requires(vertex_value_type* p) {
                node.propagate_leaf(p, p);
            }) {
                const auto& e = edges[node.edge];

                auto target = [&](vertex_ptr_type v)
                    -> vertex_value_type* {
                    return is_boundary_of_leaf(v)
                        ? nullptr
                        : &vertices[v].value;
                };

                node.propagate_leaf(
                    target(e.endpoints[0]),
                    target(e.endpoints[1])
                );
            }

            return;
        }

        // 内部ノード
        auto& l = pool[node.left];
        auto& r = pool[node.right];

        if constexpr (requires {
            node.propagate(l, r, vertices[node.center].value);
        }) {
            node.propagate(l, r, vertices[node.center].value);
        }
        else {
            node.propagate(l, r);
        }
    }
    
    // 同じ親をもつもう一方のノード
    node_ptr_type sibling(node_ptr_type v) const {
        const auto& p = pool[pool[v].parent];
        return p.left == v ? p.right : p.left;
    }
    
    bool is_left_child(node_ptr_type v) const {
        return pool[pool[v].parent].left == v;
    }
    
    // A * (B * C) -> (A * B) * C
    // のように結合順序を変え後で結合するものを一段上に持ってくる。
    // 列の順序を保つ回転とは違い、結合の順序を保つ
    // 操作されるノード X に対しその親 P を
    // Grand Parent の左右に移動するイメージ
    // 回転可能であることは呼び出し側が保証する
    void rotate_up(node_ptr_type x) {
        auto p = pool[x].parent; // parent
        auto g = pool[p].parent; // grand parent
        auto s = sibling(x); // sibiling
        auto u = sibling(p); // uncle

        push(g);
        push(p);

        bool u_left = is_left_child(u);
        bool s_left = is_left_child(s);
        bool same_side = u_left == s_left;

        bool s_path = pool[s].is_path();
        bool u_path = pool[u].is_path();
        bool g_path = pool[g].is_path();
        
        bool new_parent_is_path;
        bool flip_parent;
        bool flip_grandparent;

        if (same_side && s_path) {
            // Rotation on path
            bool g_middle = pool[g].has_middle_boundary(
                pool[pool[g].left],
                pool[pool[g].right]
            );

            new_parent_is_path = g_middle || u_path;
            flip_parent = false;
            flip_grandparent = false;

            if (g_middle && !g_path && pool[g].parent != 0) {
                flip_grandparent = is_left_child(g) == u_left;
            }
        } else {
            // Rotation on star
            new_parent_is_path = s_path || u_path;

            if (!same_side) {
                flip_parent = s_path;
                flip_grandparent = s_path;

                pool[x].flip();
            }
            else {
                flip_parent = false;
                flip_grandparent = false;

                pool[s].flip();
            }
        }
        
        // Reconnect children
        pool[p].left  = u_left ? u : s;
        pool[p].right = u_left ? s : u;
        pool[g].left  = u_left ? p : x;
        pool[g].right = u_left ? x : p;

        // Reconnect parents
        pool[x].parent = g;
        pool[u].parent = p;
        
        // Update center
        std::swap(pool[p].center, pool[g].center);

        // Update boundary count
        pool[p].cluster.boundary_count = 1 + new_parent_is_path;

        // Restore orientation invariant
        if (flip_parent) pool[p].flip();
        if (flip_grandparent) pool[g].flip();
        
        update(p);  // 追加
        update(g);  // 追加
    }
    
    node_ptr_type semi_splay_step(node_ptr_type x) {
        auto p = pool[x].parent;
        if (p == 0) return 0;

        auto g = pool[p].parent;
        if (g == 0) return 0;

        // Case 1
        if (pool[x].is_point() && pool[g].is_point()) {
            rotate_up(x);
            return g;
        }

        auto gg = pool[g].parent;
        if (gg == 0) return 0;

        // Case 2
        if (pool[p].is_path() && (pool[g].is_path() || pool[gg].is_point())) {
            push(g);
            push(p);

            bool x_left = is_left_child(x);
            bool p_left = is_left_child(p);
            bool g_left = is_left_child(g);

            if (x_left == p_left) {
                rotate_up(x);
                return g;
            }

            if (p_left == g_left) {
                rotate_up(p);
                return gg;
            }

            rotate_up(sibling(x));
            rotate_up(p);
            return gg;
        }

        return semi_splay_step(p);
    }
    
    void semi_splay(node_ptr_type x) {
        auto top = x;
        while (top != 0) {
            top = semi_splay_step(top);
        }
    }
    
    void full_splay(node_ptr_type x) {
        while (true) {
            auto top = semi_splay_step(x);
            if (top == 0) return;
            semi_splay_step(top);
        }
    }
    
    bool degree_at_least_two(vertex_ptr_type v) const {
        auto e = vertices[v].head;
        if (e == 0) return false;

        const auto& edge = edges[e];
        return edge.next[edge.index(v)] != 0;
    }
    
    void insert_edge(edge_ptr_type e) {
        auto& edge = edges[e];

        for (int i = 0; i < 2; ++i) {
            auto v = edge.endpoints[i];
            auto head = vertices[v].head;

            edge.prev[i] = 0;
            edge.next[i] = head;

            if (head != 0) {
                auto& next = edges[head];
                next.prev[next.index(v)] = e;
            }

            vertices[v].head = e;
        }
    }
    
    void erase_edge(edge_ptr_type e) {
        auto& edge = edges[e];

        for (int i = 0; i < 2; ++i) {
            auto v = edge.endpoints[i];
            auto p = edge.prev[i];
            auto n = edge.next[i];

            if (p != 0) {
                auto& prev = edges[p];
                prev.next[prev.index(v)] = n;
            }
            else {
                vertices[v].head = n;
            }

            if (n != 0) {
                auto& next = edges[n];
                next.prev[next.index(v)] = p;
            }

            edge.prev[i] = edge.next[i] = 0;
        }
    }
    
    bool has_left_boundary(node_ptr_type x) const {
        const auto& node = pool[x];

        if (node.is_leaf()) {
            auto v = edges[node.edge].endpoints[node.rev];
            return is_boundary_of_leaf(v);
        }

        return pool[node.rev ? node.right : node.left].is_path();
    }
    
    bool has_right_boundary(node_ptr_type x) const {
        const auto& node = pool[x];

        if (node.is_leaf()) {
            auto v = edges[node.edge].endpoints[!node.rev];
            return is_boundary_of_leaf(v);
        }

        return pool[node.rev ? node.left : node.right].is_path();
    }
    
    node_ptr_type find_consuming_node(vertex_ptr_type v) {
        if (vertices[v].isolated()) return 0;

        auto e = vertices[v].head;
        auto x = edges[e].leaf;

        semi_splay(x);

        if (!degree_at_least_two(v)) return x;

        bool is_left = (edges[e].endpoints[0] == v) != pool[x].rev;
        bool is_middle = false;
        bool is_right = !is_left;

        node_ptr_type last_middle_node = 0;

        while (pool[x].parent != 0) {
            auto p = pool[x].parent;
            bool x_left = is_left_child(x);

            if (x_left) {
                is_middle = is_right || (is_middle && !has_right_boundary(x));
            }
            else {
                is_middle = is_left || (is_middle && !has_left_boundary(x));
            }

            is_left = (x_left != pool[p].rev) && !is_middle;
            is_right = (x_left == pool[p].rev) && !is_middle;

            x = p;

            if (is_middle) {
                const auto& node = pool[x];

                if (!node.has_middle_boundary(pool[node.left], pool[node.right])) {
                    return x;
                }

                last_middle_node = x;
            }
        }

        return last_middle_node;
    }
    
    node_ptr_type expose(vertex_ptr_type v, node_ptr_type* consumed = nullptr) {
        auto x = find_consuming_node(v);
        
        if (consumed) *consumed = 0;

        // Isolated vertex
        if (x == 0) {
            vertices[v].exposed = true;
            return 0;
        }

        // Make the consuming node a point cluster
        while (pool[x].is_path()) {
            auto p = pool[x].parent;
            push(x);

            auto child = is_left_child(x)
                ? pool[x].left
                : pool[x].right;

            rotate_up(child);
            x = p;
        }

        // Move the consuming node close to the root
        full_splay(x);
        
        if(consumed) *consumed = x;
        
        // 境界を変更する前に遅延作用を解消
        if (pool[x].parent != 0) {
            push(pool[x].parent);
        }
        push(x);
        
        // update() で参照されるかもしれないので先に更新
        vertices[v].exposed = true;

        // Update boundary counts
        node_ptr_type root = 0;

        while (x != 0) {
            root = x;
            ++pool[x].cluster.boundary_count;
            update(x);  // 追加
            x = pool[x].parent;
        }

        return root;
    }
    
    node_ptr_type deexpose(vertex_ptr_type v) {
        auto x = find_consuming_node(v);

        // 指定解除前に根から伝播
        push_path(x);

        node_ptr_type root = 0;

        // update() で参照されるかもしれないので先に更新
        vertices[v].exposed = false;

        while (x != 0) {
            root = x;
            --pool[x].cluster.boundary_count;
            update(x);
            x = pool[x].parent;
        }

        return root;
    }
    
    node_ptr_type join(node_ptr_type l, node_ptr_type r, std::uint8_t boundary_count, vertex_ptr_type center) {
        auto x = pool.allocate();

        pool[x].left = l;
        pool[x].right = r;
        pool[x].cluster.boundary_count = boundary_count;
        pool[x].center = center;

        pool[l].parent = x;
        pool[r].parent = x;

        update(x);  // 追加
        return x;
    }
    
    void delete_all_ancestors(node_ptr_type x) {
        auto p = pool[x].parent;

        if (p != 0) {
            auto s = sibling(x);

            delete_all_ancestors(p);

            pool[s].parent = 0;
        }

        pool.free(x);
    }
    
    edge_ptr_type find_edge(vertex_ptr_type u, vertex_ptr_type v) {
        if (u == v) return 0;

        expose(u);
        auto x = expose(v);

        if (x == 0 || !pool[x].is_path()) {
            deexpose(u);
            deexpose(v);
            return 0;
        }

        while (!pool[x].is_leaf()) {
            auto l = pool[x].left;
            auto r = pool[x].right;

            bool lp = pool[l].is_path();
            bool rp = pool[r].is_path();

            if (lp && rp) break;

            x = lp ? l : r;
        }

        auto e = pool[x].is_leaf() ? pool[x].edge : 0;

        semi_splay(x);

        deexpose(u);
        deexpose(v);

        return e;
    }
    
    node_ptr_type find_root(vertex_ptr_type v) {
        if (vertices[v].isolated()) return 0;

        auto x = edges[vertices[v].head].leaf;

        semi_splay(x);

        while (pool[x].parent != 0) {
            x = pool[x].parent;
        }

        return x;
    }
    
    void update(node_ptr_type x) {
        auto& node = pool[x];

        if (node.is_leaf()) {
            const auto& e = edges[node.edge];

            if constexpr (requires {
                node.update_leaf(
                    vertices[e.endpoints[0]].value,
                    vertices[e.endpoints[1]].value
                );
            }) {
                // 部分木和
                node.update_leaf(
                    contribution(e.endpoints[0]),
                    contribution(e.endpoints[1])
                );
            }
            else if constexpr (requires {
                node.update(e.value);
            }) {
                // 直径
                node.update(e.value);
            }
            else {
                // パス積
                node.update();
            }

            return;
        }

        const auto& l = pool[node.left];
        const auto& r = pool[node.right];

        if constexpr (requires {
            node.update(l, r, vertices[node.center].value);
        }) {
            node.update(l, r, vertices[node.center].value);
        }
        else {
            node.update(l, r);
        }
    }
    
    vertex_value_type contribution(vertex_ptr_type v) const {
        if (is_boundary_of_leaf(v)) {
            return vertex_value_type{};
        }

        return vertices[v].value;
    }
    
    bool is_boundary_of_leaf(vertex_ptr_type v) const {
        return vertices[v].exposed || degree_at_least_two(v);
    }

    void push_path(node_ptr_type x) {
        path.clear();

        while (x != 0) {
            path.push_back(x);
            x = pool[x].parent;
        }

        while (!path.empty()) {
            push(path.back());
            path.pop_back();
        }
    }
    
public:
    void add(vertex_ptr_type v, std::int64_t delta) {
        expose(v);
        vertices[v].value += delta;
        deexpose(v);
    }
    
    void set(vertex_ptr_type v, const vertex_value_type& value) {
        expose(v);
        vertices[v].value = value;
        deexpose(v);
    }
    
    auto diameter(vertex_ptr_type v) {
        auto root = find_root(v);

        return root == 0
            ? edge_value_type{}
            : pool[root].cluster.diameter;
    }
    
    void set_edge(edge_ptr_type e, edge_value_type value) {
        auto x = edges[e].leaf;

        full_splay(x);

        edges[e].value = std::move(value);

        while (x != 0) {
            update(x);
            x = pool[x].parent;
        }
    }
    
    void path_add(vertex_ptr_type u, vertex_ptr_type v, std::int64_t delta) {
        if (u == v) {
            add(u, delta);
            return;
        }
        assert(connected(u, v));

        expose(u);
        auto root = expose(v);
        vertices[u].value += delta;
        pool[root].cluster.apply(delta);
        vertices[v].value += delta;
        deexpose(v);
        deexpose(u);
    }
    
    std::int64_t path_sum(vertex_ptr_type u, vertex_ptr_type v) {
        if (u == v) {
            expose(u);
            auto ans = vertices[u].value;
            deexpose(u);
            return ans;
        }

        assert(connected(u, v));

        expose(u);
        auto root = expose(v);

        auto ans = vertices[u].value
                + pool[root].cluster.sum
                + vertices[v].value;

        deexpose(v);
        deexpose(u);

        return ans;
    }
    
    vertex_value_type path_prod(vertex_ptr_type u, vertex_ptr_type v) {
        using M = typename node_type::dp_type::monoid_type;

        if (u == v) return vertices[u].value;

        assert(connected(u, v));

        expose(u);

        node_ptr_type c;
        auto root = expose(v, &c);

        const auto& r = pool[root];

        bool v_left;

        if (r.is_leaf()) {
            v_left = edges[r.edge].endpoints[r.rev] == v;
        }
        else if (c == root) {
            v_left = !has_left_boundary(root);
        }
        else {
            assert(pool[c].parent == root);
            v_left = is_left_child(c) != r.rev;
        }

        const auto& mid = v_left ? r.cluster.prod_rev : r.cluster.prod;
        
        auto ans = M::op(
            vertices[v].value,
            M::op(mid, vertices[u].value)
        );

        deexpose(v);
        deexpose(u);

        return ans;
    }
    
    std::int64_t subtree_sum(vertex_ptr_type v, vertex_ptr_type p) {
        assert(v != p);

        expose(v);
        auto x = expose(p);

        assert(x != 0 && pool[x].is_path());

        auto ans = vertices[v].value;

        while (!pool[x].is_leaf()) {
            push(x);  // 追加
            
            auto l = pool[x].left;
            auto r = pool[x].right;

            assert(pool[l].is_path() != pool[r].is_path());

            // l: Path Cluster
            // r: Point Cluster
            if (!pool[l].is_path()) {
                std::swap(l, r);
            }

            if (pool[x].center == v) {
                ans += pool[r].sum;
            }

            x = l;
        }

        semi_splay(x);

        deexpose(p);
        deexpose(v);

        return ans;
    }

    void subtree_add(vertex_ptr_type v, vertex_ptr_type p, std::int64_t delta) {
        assert(v != p);

        expose(v);
        auto x = expose(p);

        assert(x != 0 && pool[x].is_path());

        // 部分木の根は境界頂点なので直接更新する
        vertices[v].value += delta;

        // 辺 (v, p) に向かって下降する
        while (!pool[x].is_leaf()) {
            push(x);

            auto l = pool[x].left;
            auto r = pool[x].right;

            assert(pool[l].is_path() != pool[r].is_path());

            // l: Path Cluster
            // r: Point Cluster
            if (!pool[l].is_path()) {
                std::swap(l, r);
            }

            // v 側の枝に作用を適用する
            if (pool[x].center == v) {
                pool[r].apply(delta);
            }

            x = l;
        }

        // 変更したクラスタの祖先を下から再計算する
        for (auto y = pool[x].parent; y != 0; y = pool[y].parent) {
            update(y);
        }

        semi_splay(x);

        deexpose(p);
        deexpose(v);
    }
};

} // namespace stk
