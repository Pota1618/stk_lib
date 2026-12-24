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
	using map_monoid = MM;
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
	
	// TODO : has_lazy の subtree info への埋め込み
	bool has_lazy;
    
    constexpr lazy_avl_tree_node() : 
        key(key_monoid::e()), prod(key_monoid::e()), lazy(lazy_monoid::e()),
        left(0), right(0), subtree_info(0), has_lazy(false) {}
    constexpr lazy_avl_tree_node(const key_type& x) : 
        key(x), prod(x), lazy(lazy_monoid::e()),
        left(0), right(0), subtree_info(0b1000001), has_lazy(false) {}
    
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
		has_lazy = true;
	}
    
    void propagate(node_type& left, node_type& right) {
		if(left.size() != 0) left.map(lazy);
		if(right.size() != 0) right.map(lazy);
		lazy = MM::lazy_monoid::e();
		has_lazy = false;
	}
};

template <map_monoid_concept MM>
struct reversible_lazy_avl_tree_node : lazy_avl_tree_node<MM> {
	using base_type = lazy_avl_tree_node<MM>;
	using node_type = reversible_lazy_avl_tree_node;
	using node_ptr_type = std::int64_t;
	using map_monoid = MM;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool is_key_monoid_commutative = commutative_concept<key_monoid>;
	
	bool rev;
	[[no_unique_address]]
	stk::internal::conditional_member_t<!is_key_monoid_commutative, key_type> prod_rev;
	
	constexpr reversible_lazy_avl_tree_node() requires (!is_key_monoid_commutative) : 
		base_type(), rev(false), prod_rev(key_monoid::e()) {}
	explicit reversible_lazy_avl_tree_node(const key_type& x) requires (!is_key_monoid_commutative) : 
		base_type(x), rev(false), prod_rev(x) {}
		
	constexpr reversible_lazy_avl_tree_node() requires (is_key_monoid_commutative) : 
		base_type(), rev(false) {}
	explicit reversible_lazy_avl_tree_node(const key_type& x) requires (is_key_monoid_commutative) : 
		base_type(x), rev(false) {}
	
	void propagate(node_type& left, node_type& right) {
		if(left.size() != 0) left.map(this->lazy, rev);
		if(right.size() != 0) right.map(this->lazy, rev);
		this->lazy = MM::lazy_monoid::e();
		rev = false;
	}
	
	void map(const lazy_type& f, bool flip) {
		this->key = MM::mapping(f, this->key);
		this->prod = MM::mapping(MM::power(f, base_type::size()), this->prod);
		if constexpr (!is_key_monoid_commutative)
			prod_rev = MM::mapping(MM::power(f, base_type::size()), prod_rev);
		if(flip) {
			std::swap(this->left, this->right);
			if constexpr (!is_key_monoid_commutative) std::swap(this->prod, prod_rev);
		}
		this->lazy = MM::lazy_monoid::op(f, this->lazy);
		rev = flip != rev;
	}
	
	void update(const node_type& left, const node_type& right) {
		base_type::update(left, right);
		
		if constexpr (!is_key_monoid_commutative) {
			prod_rev = key_monoid::op(
					left.prod_rev, key_monoid::op(
					this->key,
					right.prod_rev
				)
			);
		}
	}
};

} // namespace stk
