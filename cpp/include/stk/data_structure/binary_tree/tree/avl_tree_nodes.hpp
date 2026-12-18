#pragma once

#include <memory>
#include <cstdint>

#include "stk/math/algebraic_structure_concepts.hpp"
#include "stk/internal/storage.hpp"

namespace stk {

template <typename T>
struct avl_tree_node {
	using key_type = T;
    using node_type = avl_tree_node;
    using node_ptr_type = std::shared_ptr<node_type>;
    key_type key;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    constexpr avl_tree_node()
        : key(T()), left(nullptr), right(nullptr),
            subtree_info(0) {}
    explicit avl_tree_node(const key_type& x)
        : key(x), left(nullptr), right(nullptr),
            subtree_info(0b1000001) {}
    
	inline static std::int64_t size(node_ptr_type node) { return node ? (node->subtree_info >> 6) : 0; }
    inline static std::int8_t height(node_ptr_type node) { return node ? (node->subtree_info & 0b111111) : 0; }
    inline void update() {
        subtree_info = ((size(left) + 1 + size(right)) << 6) | (1 + std::max(height(left), height(right)));
    }
};

template <monoid_concept M>
struct foldable_avl_tree_node {
    using key_monoid = M;
    using key_type = M::value_type;
    using node_type = foldable_avl_tree_node;
    using node_ptr_type = std::shared_ptr<node_type>;
    key_type key;
    key_type prod;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    constexpr foldable_avl_tree_node() :
        key(key_monoid::e()), prod(key_monoid::e()),
        left(nullptr), right(nullptr), subtree_info(0) {}
    explicit foldable_avl_tree_node(const key_type& x) :
        key(x), prod(x), left(nullptr), right(nullptr), subtree_info(0b1000001) {}
    ~foldable_avl_tree_node() = default;
    
    inline static std::int64_t size(node_ptr_type node) { return node ? (node->subtree_info >> 6) : 0; }
    inline static std::int8_t height(node_ptr_type node) { return node ? (node->subtree_info & 0b111111) : 0; }
    
    inline void update() { 
        subtree_info = ((size(left) + 1 + size(right)) << 6) | (1 + std::max(height(left), height(right)));
        prod = key_monoid::op(
				(right ? right->prod : key_monoid::e()), key_monoid::op(
				key,
				(left ? left->prod : key_monoid::e())
			)
		);
	}
};

} // namespace stk
