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

struct splay_top_tree_node {
    using node_type = splay_top_tree_node;
    using node_ptr_type = std::int64_t;
    using edge_ptr_type = std::int64_t;
    using vertex_ptr_type = std::int64_t;
    
    using vertex_value_type = std::int64_t;
    using edge_value_type = internal::empty<struct edge_value_tag>;

    static constexpr edge_value_type default_edge_value{};

    vertex_ptr_type center = -1; // 左右の子の共有頂点
    edge_ptr_type edge = 0;
    node_ptr_type parent = 0;
    node_ptr_type left = 0;
    node_ptr_type right = 0;

    std::uint8_t boundary_count = 0;
    bool rev = false;

    constexpr bool is_leaf() const { return left == 0; }
    constexpr bool is_path() const { return boundary_count == 2; }
    constexpr bool is_point() const { return boundary_count <= 1; }
    
    void flip() {
        rev ^= 1;
    }

    void propagate(node_type& l, node_type& r) {
        if (!rev) return;

        std::swap(left, right);
        l.flip();
        r.flip();
        rev = false;
    }
    
    // # of middle_boundaries = [今の boundary count] - ([左の境界が二つある] + [右の境界が二つある]) > 0
    // 境界をくっつけて新たなクラスターをつくる時の話。
    // 境界の個数がパスグラフからの綺麗な一般化になっているので、これが成り立つ。
    constexpr bool has_middle_boundary(const node_type& l, const node_type& r) const {
        return boundary_count > l.is_path() + r.is_path();
    }
    
    void update() {}

    void update(const node_type&, const node_type&) {}
};

struct distance_top_tree_node : splay_top_tree_node {
    using node_type = distance_top_tree_node;

    std::int64_t distance = 0;

    void update() {
        distance = is_path();
    }

    void update(const node_type& l, const node_type& r) {
        distance = is_path() ? l.distance + r.distance : 0;
    }
};

struct path_sum_node : splay_top_tree_node {
    using base_type = splay_top_tree_node;
    using node_type = path_sum_node;

    std::int64_t sum = 0;
    
    std::int64_t count = 0;
    std::int64_t lazy = 0;

    void apply(std::int64_t delta) {
        if (count == 0) return;
        sum += delta * count;
        lazy += delta;
    }

    void propagate(node_type& l, node_type& r, std::int64_t& value) {
        if (lazy != 0) {
            l.apply(lazy);
            r.apply(lazy);
            if (l.is_path() && r.is_path()) value += lazy;
            lazy = 0;
        }
        base_type::propagate(l, r);
    }

    void update() {
        sum = count = 0;
    }

    void update(const node_type& l, const node_type& r, std::int64_t value) {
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
};

template <monoid_concept M>
struct path_prod_node : splay_top_tree_node {
    using base_type = splay_top_tree_node;
    using monoid_type = M;
    using node_type = path_prod_node;
    using value_type = M::value_type;
    using vertex_value_type = value_type;

    value_type prod = M::e();
    value_type prod_rev = M::e();

    const value_type& forward() const {
        return rev ? prod_rev : prod;
    }

    const value_type& backward() const {
        return rev ? prod : prod_rev;
    }

    void propagate(node_type& l, node_type& r) {
        if (!rev) return;

        std::swap(prod, prod_rev);
        base_type::propagate(l, r);
    }

    void update() {
        prod = prod_rev = M::e();
    }

    void update(
        const node_type& l,
        const node_type& r,
        const value_type& value
    ) {
        if (!is_path()) {
            prod = prod_rev = M::e();
            return;
        }

        // compress
        if (l.is_path() && r.is_path()) {
            prod = M::op(
                r.forward(),
                M::op(value, l.forward())
            );

            prod_rev = M::op(
                l.backward(),
                M::op(value, r.backward())
            );
        }
        // rake
        else {
            const auto& child = l.is_path() ? l : r;

            prod = child.forward();
            prod_rev = child.backward();
        }
    }
};

struct diameter_node : splay_top_tree_node {
    using base_type = splay_top_tree_node;
    using node_type = diameter_node;
    using value_type = std::int64_t;
    using edge_value_type = value_type;

    static constexpr edge_value_type default_edge_value = 1;

    value_type length = 0;
    value_type diameter = 0;
    value_type left_max = 0;
    value_type right_max = 0;

    value_type left_far() const {
        return rev ? right_max : left_max;
    }

    value_type right_far() const {
        return rev ? left_max : right_max;
    }

    void propagate(node_type& l, node_type& r) {
        if (!rev) return;

        std::swap(left_max, right_max);
        base_type::propagate(l, r);
    }
    
    void update(value_type w) {
        diameter = w;
        length = is_path() ? w : 0;
        left_max = right_max = boundary_count ? w : 0;
    }
    
    void update(const node_type& l, const node_type& r) {
        diameter = std::max({
            l.diameter,
            r.diameter,
            l.right_far() + r.left_far()
        });

        length = is_path() ? l.length + r.length : 0;

        if (boundary_count == 0) {
            left_max = right_max = 0;
            return;
        }

        auto a = std::max(
            l.left_far(),
            l.length + r.left_far()
        );

        auto b = std::max(
            r.right_far(),
            r.length + l.right_far()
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
        count = 2 - boundary_count;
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
