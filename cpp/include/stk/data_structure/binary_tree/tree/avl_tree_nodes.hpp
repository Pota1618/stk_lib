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

template <typename T>
struct persistent_avl_tree_node {
	using key_type = T;
    using node_type = persistent_avl_tree_node;
    using node_ptr_type = std::int64_t;
    key_type key;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    using allocator_type = typename internal::memory_allocator<node_type>;
    inline static allocator_type pool_ = allocator_type(std::vector<node_type>(1));

    constexpr persistent_avl_tree_node()
        : key(T()), left(0), right(0), subtree_info(0) {}
    constexpr persistent_avl_tree_node(const key_type& x)
        : key(x), left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() const { return subtree_info >> 6; }
    inline std::int8_t height() const { return subtree_info & 0b111111; }
    inline std::int8_t balance_factor() const { return pool_.get(left).height() - pool_.get(right).height(); }
    
    inline void update() {
        subtree_info = ((pool_.get(left).size() + 1 + pool_.get(right).size()) << 6) | 
                        (1 + std::max(pool_.get(left).height(), pool_.get(right).height()));
    }
};

template <monoid_concept M>
struct persistent_foldable_avl_tree_node {
    using key_monoid = M;
	using key_type = M::value_type;
    using node_type = persistent_foldable_avl_tree_node;
    using node_ptr_type = std::int64_t;
    key_type key;
    key_type prod;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    using allocator_type = typename internal::memory_allocator<node_type>;
    inline static allocator_type pool_ = allocator_type(std::vector<node_type>(1));

    constexpr persistent_foldable_avl_tree_node()
        : key(M::e()), prod(M::e()), left(0), right(0), subtree_info(0) {}
    constexpr persistent_foldable_avl_tree_node(const key_type& x)
        : key(x), prod(x), left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() const { return subtree_info >> 6; }
    inline std::int8_t height() const { return subtree_info & 0b111111; }
    inline std::int8_t balance_factor() const { return pool_.get(left).height() - pool_.get(right).height(); }
    
    inline void update() {
        subtree_info = ((pool_.get(left).size() + 1 + pool_.get(right).size()) << 6) | 
                        (1 + std::max(pool_.get(left).height(), pool_.get(right).height()));
        prod = key_monoid::op(
				(pool_.get(right).prod), key_monoid::op(
				key,
				(pool_.get(left).prod)
			)
		);
    }
};

} // namespace stk
