#pragma once

#include <memory>
// #include <type_traits>
// #include <variant>

#include "stk/math/algebraic_structure_concepts.hpp"
#include "stk/internal/storage.hpp"

namespace stk {

// standard BST node
// Enable path copying for full persistency
template <typename T>
struct randomized_tree_node {
	using key_type = T;
	using node_type = randomized_tree_node;
	using node_ptr_type = std::int64_t;
	key_type key;
	node_ptr_type left, right;
	int64_t subtree_info; // [62][1][1] ... size, rev, has_lazy
	
	inline static constexpr int64_t has_lazy_mask = 0b01;
	inline static constexpr int64_t rev_mask = 0b10;
	
	constexpr randomized_tree_node() : key(T()), left(0), right(0), subtree_info(0) {}
	explicit randomized_tree_node(const key_type& x) : key(x), left(0), right(0), subtree_info(0b100) {}
	
	inline std::int64_t size() const { return subtree_info >> 2; }
	inline void update(const node_type& left, const node_type& right) {
		subtree_info &= has_lazy_mask | rev_mask;
		subtree_info |= (1 + left.size() + right.size()) << 2;
	}
};

template <monoid_concept M>
struct foldable_randomized_tree_node : public randomized_tree_node<typename M::value_type> {
	using base_type = randomized_tree_node<typename M::value_type>;
	using key_monoid = M;
	using key_type = M::value_type;
	using node_type = foldable_randomized_tree_node;
	using node_ptr_type = std::int64_t;
	key_type prod;
	
	constexpr foldable_randomized_tree_node() : base_type(key_monoid::e()), prod(key_monoid::e()) {
		this->subtree_info = 0;
	}
	explicit foldable_randomized_tree_node(const key_type& x) : base_type(x), prod(x) {}
	
	inline void update(const node_type& left, const node_type& right) { 
		base_type::update(left, right);
		prod = key_monoid::op(
				right.prod, key_monoid::op(
				this->key,
				left.prod)
			);
	}
};

template <map_monoid_concept MM>
struct lazy_randomized_tree_node : public foldable_randomized_tree_node<typename MM::data_monoid> {
	using base_type = foldable_randomized_tree_node<typename MM::data_monoid>;
	using node_type = lazy_randomized_tree_node;
	using node_ptr_type = std::int64_t;
	using map_monoid = MM;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	
	lazy_type lazy;
	
	constexpr lazy_randomized_tree_node() : base_type(), lazy(lazy_monoid::e()) {}
	explicit lazy_randomized_tree_node(const key_type& x) : base_type(x), lazy(lazy_monoid::e()) {}
	
	inline bool has_lazy() const { return this->subtree_info & this->has_lazy_mask; }
	
	void map(const lazy_type& f) {
		this->key = MM::mapping(f, this->key);
		this->prod = MM::mapping(MM::power(f, this->size()), this->prod);
		lazy = MM::lazy_monoid::op(f, lazy);
		this->subtree_info |= this->has_lazy_mask; // has_lazy = true;
	}
	
	void propagate(node_type& left, node_type& right) {
		if(left.size() != 0) left.map(lazy);
		if(right.size() != 0) right.map(lazy);
		lazy = MM::lazy_monoid::e();
		this->subtree_info &= ~(this->has_lazy_mask); // has_lazy = false;
	}
};

template <map_monoid_concept MM>
struct reversible_lazy_randomized_tree_node : lazy_randomized_tree_node<MM> {
	using base_type = lazy_randomized_tree_node<MM>;
	using node_type = reversible_lazy_randomized_tree_node;
	using node_ptr_type = std::int64_t;
	using map_monoid = MM;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool is_key_monoid_commutative = commutative_concept<key_monoid>;
	
	[[no_unique_address]]
	stk::internal::conditional_member_t<!commutative_concept<key_monoid>, key_type> prod_rev;
	
	constexpr reversible_lazy_randomized_tree_node() requires (!is_key_monoid_commutative) : 
		base_type(), prod_rev(key_monoid::e()) {}
	explicit reversible_lazy_randomized_tree_node(const key_type& x) requires (!is_key_monoid_commutative) : 
		base_type(x), prod_rev(x) {}
		
	constexpr reversible_lazy_randomized_tree_node() requires (is_key_monoid_commutative) : 
		base_type() {}
	explicit reversible_lazy_randomized_tree_node(const key_type& x) requires (is_key_monoid_commutative) : 
		base_type(x) {}
		
	inline bool rev() const { return this->subtree_info & this->rev_mask; }
	
	void propagate(node_type& left, node_type& right) {
		if(left.size() != 0) left.map(this->lazy, rev());
		if(right.size() != 0) right.map(this->lazy, rev());
		this->lazy = MM::lazy_monoid::e();
		
		// 両方 false にセット
		// this->subtree_info &= ~(this->rev_mask | this->has_lazy_mask);
		this->subtree_info &= ~(this->rev_mask | this->has_lazy_mask);
	}
	
	void map(const lazy_type& f, bool flip) {
		this->key = MM::mapping(f, this->key);
		this->prod = MM::mapping(MM::power(f, this->size()), this->prod);
		if constexpr (!is_key_monoid_commutative)
			prod_rev = MM::mapping(MM::power(f, this->size()), prod_rev);
		if(flip) {
			std::swap(this->left, this->right);
			if constexpr (!is_key_monoid_commutative) std::swap(this->prod, prod_rev);
		}
		this->lazy = MM::lazy_monoid::op(f, this->lazy);
		this->subtree_info ^= flip * this->rev_mask; // rev = flip != rev;
		
		this->subtree_info |= this->has_lazy_mask;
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

} // namespace stk;
