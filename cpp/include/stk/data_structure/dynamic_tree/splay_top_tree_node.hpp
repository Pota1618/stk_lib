#pragma once

#include "stk/internal/storage.hpp"
#include "stk/math/algebraic_structure_concepts.hpp"

namespace stk {

template <class T>
struct top_tree_vertex {
    using value_type = T;
    using edge_ptr_type = std::int64_t;

    edge_ptr_type head = 0;
    bool exposed = false;

    value_type value{};

    constexpr bool isolated() const {
        return head == 0;
    }
};

template <class T>
struct top_tree_edge {
    using value_type = T;
    using vertex_ptr_type = std::int64_t;
    using edge_ptr_type = std::int64_t;
    using node_ptr_type = std::int64_t;

    [[no_unique_address]] value_type value{};

    vertex_ptr_type endpoints[2] = {};
    edge_ptr_type prev[2] = {};
    edge_ptr_type next[2] = {};

    node_ptr_type leaf = 0;

    constexpr int index(vertex_ptr_type v) const {
        return endpoints[1] == v;
    }

    constexpr vertex_ptr_type other(vertex_ptr_type v) const {
        return endpoints[index(v) ^ 1];
    }
};

struct top_tree_cluster_base {
    using vertex_value_type = std::int64_t;
    using edge_value_type = internal::empty<struct edge_value_tag>;

    static constexpr edge_value_type default_edge_value{};
    
    std::uint8_t boundary_count = 0;

    constexpr bool is_path() const {
        return boundary_count == 2;
    }

    constexpr bool is_point() const {
        return boundary_count <= 1;
    }

    constexpr bool has_middle_boundary(
        const top_tree_cluster_base& l,
        const top_tree_cluster_base& r
    ) const {
        return boundary_count > l.is_path() + r.is_path();
    }
};

struct empty_top_tree_dp : top_tree_cluster_base {
    void leaf() {}

    void join(
        const empty_top_tree_dp&,
        const empty_top_tree_dp&
    ) {}
};

struct distance_dp : top_tree_cluster_base {
    std::int64_t distance = 0;

    void leaf() {
        distance = is_path() ? 1 : 0;
    }

    void join(
        const distance_dp& l,
        const distance_dp& r
    ) {
        distance = is_path()
            ? l.distance + r.distance
            : 0;
    }
};

struct weighted_distance_dp : distance_dp {
    using edge_value_type = std::int64_t;

    static constexpr edge_value_type default_edge_value = 1;

    void leaf(edge_value_type w) {
        distance = is_path() ? w : 0;
    }
};

struct path_sum_dp : top_tree_cluster_base {
    using vertex_value_type = std::int64_t;

    std::int64_t sum = 0;
    std::int64_t count = 0;
    std::int64_t lazy = 0;

    void apply(std::int64_t delta) {
        if (count == 0) return;

        sum += delta * count;
        lazy += delta;
    }

    void leaf() {
        sum = count = 0;
    }

    void join(
        const path_sum_dp& l,
        const path_sum_dp& r,
        const vertex_value_type& value
    ) {
        if (!is_path()) {
            sum = count = 0;
            return;
        }

        sum = l.sum + r.sum;
        count = l.count + r.count;

        if (l.is_path() && r.is_path()) {
            sum += value;
            ++count;
        }
    }

    void propagate(
        path_sum_dp& l,
        path_sum_dp& r,
        vertex_value_type& value
    ) {
        if (lazy != 0) {
            l.apply(lazy);
            r.apply(lazy);

            if (l.is_path() && r.is_path()) {
                value += lazy;
            }

            lazy = 0;
        }
    }
};

struct diameter_dp : top_tree_cluster_base {
    using value_type = std::int64_t;
    using edge_value_type = value_type;

    static constexpr edge_value_type default_edge_value = 1;

    value_type length = 0;
    value_type diameter = 0;
    value_type left_max = 0;
    value_type right_max = 0;

    void reverse() {
        std::swap(left_max, right_max);
    }

    void leaf(edge_value_type w) {
        diameter = w;
        length = is_path() ? w : 0;
        left_max = right_max = boundary_count ? w : 0;
    }

    void join(
        const diameter_dp& l,
        const diameter_dp& r
    ) {
        diameter = std::max({
            l.diameter,
            r.diameter,
            l.right_max + r.left_max
        });

        length = is_path() ? l.length + r.length : 0;

        if (boundary_count == 0) {
            left_max = right_max = 0;
            return;
        }

        auto a = std::max(
            l.left_max,
            l.length + r.left_max
        );

        auto b = std::max(
            r.right_max,
            r.length + l.right_max
        );

        if (is_path()) {
            left_max = a;
            right_max = b;
        }
        else {
            left_max = right_max = l.is_path() ? a : b;
        }
    }
};

template <monoid_concept M>
struct path_prod_dp : top_tree_cluster_base {
    using monoid_type = M;
    using vertex_value_type = typename M::value_type;

    vertex_value_type prod = M::e();
    vertex_value_type prod_rev = M::e();

    void reverse() {
        std::swap(prod, prod_rev);
    }

    void leaf() {
        prod = prod_rev = M::e();
    }

    void join(
        const path_prod_dp& l,
        const path_prod_dp& r,
        const vertex_value_type& value
    ) {
        if (!is_path()) {
            prod = prod_rev = M::e();
        }
        else if (l.is_path() && r.is_path()) {
            // Compress
            prod = M::op(
                r.prod,
                M::op(value, l.prod)
            );

            prod_rev = M::op(
                l.prod_rev,
                M::op(value, r.prod_rev)
            );
        }
        else {
            // Rake
            const auto& child = l.is_path() ? l : r;

            prod = child.prod;
            prod_rev = child.prod_rev;
        }
    }
};

template <class DP>
struct splay_top_tree_dp_node {
    using node_type = splay_top_tree_dp_node;
    using dp_type = DP;

    using node_ptr_type = std::int64_t;
    using edge_ptr_type = std::int64_t;
    using vertex_ptr_type = std::int64_t;

    using vertex_value_type = typename dp_type::vertex_value_type;
    using edge_value_type = typename dp_type::edge_value_type;

    static constexpr edge_value_type default_edge_value = dp_type::default_edge_value;
    
    vertex_ptr_type center = -1;
    edge_ptr_type edge = 0;

    node_ptr_type parent = 0;
    node_ptr_type left = 0;
    node_ptr_type right = 0;

    bool rev = false;

    dp_type cluster{};

    constexpr bool is_leaf() const {
        return left == 0;
    }

    constexpr bool is_path() const {
        return cluster.is_path();
    }

    constexpr bool is_point() const {
        return cluster.is_point();
    }

    constexpr bool has_middle_boundary(
        const node_type& l,
        const node_type& r
    ) const {
        return cluster.has_middle_boundary(l.cluster, r.cluster);
    }

    void flip() {
        rev ^= 1;
        reverse_cluster();
    }

    void propagate(node_type& l, node_type& r) {
        if (!rev) return;

        std::swap(left, right);
        l.flip();
        r.flip();

        rev = false;
    }
    
    void propagate(
        node_type& l,
        node_type& r,
        vertex_value_type& value
    ) requires requires { cluster.propagate(l.cluster, r.cluster, value); } {
        cluster.propagate(l.cluster, r.cluster, value);

        propagate(l, r);
    }

    void update() requires requires { cluster.leaf(); } {
        cluster.leaf();
        if (rev) reverse_cluster();
    }

    void update(const edge_value_type& w) requires requires { cluster.leaf(w); } {
        cluster.leaf(w);
        if (rev) reverse_cluster();
    }

    void update(
        const node_type& l,
        const node_type& r
    ) requires requires { cluster.join(l.cluster, r.cluster); } {
        cluster.join(l.cluster, r.cluster);
        if (rev) reverse_cluster();
    }

    void update(
        const node_type& l,
        const node_type& r,
        const vertex_value_type& value
    ) requires requires { cluster.join(l.cluster, r.cluster, value); } {
        cluster.join(l.cluster, r.cluster, value);
        if (rev) reverse_cluster();
    }
    
    void reverse_cluster() {
        if constexpr (requires { cluster.reverse(); }) {
            cluster.reverse();
        }
    }
};

using splay_top_tree_node = splay_top_tree_dp_node<empty_top_tree_dp>;

using distance_top_tree_node = splay_top_tree_dp_node<distance_dp>;

using weighted_distance_top_tree_node = splay_top_tree_dp_node<weighted_distance_dp>;

using path_sum_node = splay_top_tree_dp_node<path_sum_dp>;

template <monoid_concept M>
using path_prod_node = splay_top_tree_dp_node<path_prod_dp<M>>;

using diameter_node = splay_top_tree_dp_node<diameter_dp>;

struct subtree_sum_node : splay_top_tree_node {
    using base_type = splay_top_tree_node;
    using node_type = subtree_sum_node;
    using value_type = std::int64_t;

    value_type sum = 0;
    std::int64_t count = 0;
    value_type lazy = 0;

    void apply(value_type delta) {
        if (count == 0) return;

        sum += delta * count;
        lazy += delta;
    }

    void update_leaf(value_type a, value_type b) {
        sum = a + b;

        // 葉はちょうど2頂点を含む
        count = 2 - cluster.boundary_count;
    }

    void update(const node_type& l, const node_type& r, value_type value) {
        sum = l.sum + r.sum;
        count = l.count + r.count;

        // 共有頂点が内部に入る場合のみ加える
        if (!has_middle_boundary(l, r)) {
            sum += value;
            ++count;
        }
    }
    
    void propagate_leaf(value_type* a, value_type* b) {
        if (lazy == 0) return;

        if (a) *a += lazy;
        if (b) *b += lazy;

        lazy = 0;
    }
    
    void propagate(node_type& l, node_type& r, value_type& value) {
        if (lazy != 0) {
            l.apply(lazy);
            r.apply(lazy);

            if (!has_middle_boundary(l, r)) {
                value += lazy;
            }

            lazy = 0;
        }

        base_type::propagate(l, r);
    }
};

} // namespace stk
