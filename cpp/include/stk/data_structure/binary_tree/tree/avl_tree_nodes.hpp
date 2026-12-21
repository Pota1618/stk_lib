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
    using node_ptr_type = std::int64_t;
    key_type key;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    constexpr avl_tree_node()
        : key(T()), left(0), right(0), subtree_info(0) {}
    constexpr avl_tree_node(const key_type& x)
        : key(x), left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() const { return subtree_info >> 6; }
    inline std::int8_t height() const { return subtree_info & 0b111111; }
    
    inline void update(const node_type& left, const node_type& right) {
        subtree_info = ((left.size() + 1 + right.size()) << 6) | 
                        (1 + std::max(left.height(), right.height()));
    }
};

template <monoid_concept M>
struct foldable_avl_tree_node {
    using key_monoid = M;
	using key_type = M::value_type;
    using node_type = foldable_avl_tree_node;
    using node_ptr_type = std::int64_t;
    key_type key;
    key_type prod;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]

    constexpr foldable_avl_tree_node()
        : key(M::e()), prod(M::e()), left(0), right(0), subtree_info(0) {}
    constexpr foldable_avl_tree_node(const key_type& x)
        : key(x), prod(x), left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() const { return subtree_info >> 6; }
    inline std::int8_t height() const { return subtree_info & 0b111111; }
    
    inline void update(const node_type& left, const node_type& right) {
        subtree_info = ((left.size() + 1 + right.size()) << 6) | 
                        (1 + std::max(left.height(), right.height()));
        prod = key_monoid::op(
				right.prod, key_monoid::op(
				key,
				left.prod
			)
		);
    }
};

template <map_monoid_concept MM>
struct lazy_avl_tree_node {
    using key_monoid = MM::data_monoid;
    using lazy_monoid = MM::lazy_monoid;
    using key_type = key_monoid::value_type;
    using lazy_type = lazy_monoid::value_type;
    using node_type = lazy_avl_tree_node;
    using node_ptr_type = std::int64_t;
    key_type key;
    key_type prod;
    lazy_type lazy;
    node_ptr_type left, right;
    std::int64_t subtree_info;
    
    constexpr lazy_avl_tree_node() : 
        key(key_monoid::e()), prod(key_monoid::e()), lazy(lazy_monoid::e()),
        left(0), right(0), subtree_info(0) {}
    constexpr lazy_avl_tree_node(const key_type& x) : 
        key(x), prod(x), lazy(lazy_monoid::e()),
        left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() const { return subtree_info >> 6; }
    inline std::int8_t height() const { return subtree_info & 0b111111; }
    
    void update(const node_type& left, const node_type& right) {
        subtree_info = ((left.size() + 1 + right.size()) << 6) | 
                        (1 + std::max(left.height(), right.height()));
        prod = key_monoid::op(
				right.prod, key_monoid::op(
				key,
				left.prod
			)
		);
    }
    
    void map(const lazy_type& f) {
		key = MM::mapping(f, key);
		prod = MM::mapping(MM::power(f, size()), prod);
		lazy = MM::lazy_monoid::op(f, lazy);
	}
    
    void propagate(node_type& left, node_type& right) {
		if(left.size() != 0) left.map(lazy);
		if(right.size() != 0) right.map(lazy);
		lazy = MM::lazy_monoid::e();
	}
};

} // namespace stk
