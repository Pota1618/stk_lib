#pragma once

#include <memory>
#include <type_traits>
#include <variant>

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "../internal/binary_tree_node_concepts.hpp"
#include "stk/internal/storage.hpp"

namespace stk {

// standard BST node
// Enable path copying for full persistency
template <typename T, bool EnablePathCopying = false>
struct randomized_binary_search_tree_node {
	using key_type = T;
	using node_type = randomized_binary_search_tree_node;
	using node_ptr_type = std::shared_ptr<node_type>;
	key_type key;
	node_ptr_type left, right;
	int64_t subtree_size;
	static constexpr bool enable_path_copying = EnablePathCopying;
	
	constexpr randomized_binary_search_tree_node() : key(T()), left(nullptr), right(nullptr), subtree_size(0) {}
	explicit randomized_binary_search_tree_node(const key_type& x) : key(x), left(nullptr), right(nullptr), subtree_size(1) {}
	~randomized_binary_search_tree_node() = default;
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
	inline void update() { subtree_size = 1 + size(left) + size(right); }
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
};

template <Monoid M, bool EnablePathCopying = false>
struct foldable_randomized_binary_search_tree_node {
	using key_monoid = M;
	using key_type = M::value_type;
	using node_type = foldable_randomized_binary_search_tree_node;
	using node_ptr_type = std::shared_ptr<node_type>;
	key_type key;
	key_type prod;
	node_ptr_type left, right;
	int64_t subtree_size;
	static constexpr bool enable_path_copying = EnablePathCopying;
	
	constexpr foldable_randomized_binary_search_tree_node() : 
		key(key_monoid::e()), prod(key_monoid::e()),
		left(nullptr), right(nullptr), subtree_size(0) {}
	explicit foldable_randomized_binary_search_tree_node(const key_type& x) :
		key(x), prod(x), left(nullptr), right(nullptr), subtree_size(1) {}
	~foldable_randomized_binary_search_tree_node() = default;
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
	inline void update() { 
		subtree_size = 1 + size(left) + size(right);
		
		prod = key_monoid::op(
				(right ? right->prod : key_monoid::e()), key_monoid::op(
				key,
				(left ? left->prod : key_monoid::e())
			)
		);
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
};

template <MapMonoid MM, bool EnablePathCopying = false>
struct lazy_randomized_binary_search_tree_node {
	using node_type = lazy_randomized_binary_search_tree_node;
	using node_ptr_type = std::shared_ptr<node_type>;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool enable_path_copying = EnablePathCopying;
	
	node_ptr_type left, right;
	int64_t subtree_size;
	
	key_type key, prod;
	lazy_type lazy;
	
	lazy_randomized_binary_search_tree_node() : 
		left(nullptr), right(nullptr), subtree_size(1),
		key(key_monoid::e()), prod(key_monoid::e()), lazy(lazy_monoid::e()) {}
	explicit lazy_randomized_binary_search_tree_node(const key_type& x) : 
		left(nullptr), right(nullptr), subtree_size(1),
		key(x), prod(x), lazy(lazy_monoid::e()) {}
		
	void propagate() {
		if constexpr (enable_path_copying) {
			left = std::move(duplicate_node(left));
			right = std::move(duplicate_node(right));
		}
		if(left) left->map(lazy);
		if(right) right->map(lazy);
		lazy = MM::lazy_monoid::e();
	}
	
	void map(const lazy_type& f) {
		key = MM::mapping(f, key);
		prod = MM::mapping(MM::power(f, subtree_size), prod);
		lazy = MM::lazy_monoid::op(f, lazy);
	}
	
	void update() {
		subtree_size = size(left) + 1 + size(right);
		
		prod = key_monoid::op(
				(right ? right->prod : key_monoid::e()), key_monoid::op(
				key,
				(left ? left->prod : key_monoid::e())
			)
		);
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
};

template <MapMonoid MM, bool EnablePathCopying = false>
struct reversible_randomized_binary_search_tree_node {
	using node_type = reversible_randomized_binary_search_tree_node;
	using node_ptr_type = std::shared_ptr<node_type>;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool is_key_monoid_commutative = Commutative<key_monoid>;
	static constexpr bool enable_path_copying = EnablePathCopying;
	
	node_ptr_type left, right;
	int64_t subtree_size;
	bool rev;
	
	key_type key, prod;
	[[no_unique_address]]
	stk::internal::conditional_member_t<!Commutative<key_monoid>, key_type> prod_rev;
	lazy_type lazy;
	
	constexpr reversible_randomized_binary_search_tree_node() requires (!is_key_monoid_commutative) : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(key_monoid::e()), prod(key_monoid::e()), prod_rev(key_monoid::e()), lazy(lazy_monoid::e()) {}
	explicit reversible_randomized_binary_search_tree_node(const key_type& x) requires (!is_key_monoid_commutative) : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(x), prod(x), prod_rev(x), lazy(lazy_monoid::e()) {}
		
	constexpr reversible_randomized_binary_search_tree_node() requires (is_key_monoid_commutative) : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(key_monoid::e()), prod(key_monoid::e()), lazy(lazy_monoid::e()) {}
	explicit reversible_randomized_binary_search_tree_node(const key_type& x) requires (is_key_monoid_commutative) : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(x), prod(x), lazy(lazy_monoid::e()) {}
	
	void propagate() {
		if constexpr (enable_path_copying) {
			left = duplicate_node(left);
			right = duplicate_node(right);
		}
		
		if(left) left->map(lazy, rev);
		if(right) right->map(lazy, rev);
		lazy = MM::lazy_monoid::e();
		rev = false;
	}
	
	void map(const lazy_type& f, bool flip) {
		key = MM::mapping(f, key);
		prod = MM::mapping(MM::power(f, subtree_size), prod);
		if constexpr (!is_key_monoid_commutative)
			prod_rev = MM::mapping(MM::power(f, subtree_size), prod_rev);
		if(flip) {
			std::swap(left, right);
			if constexpr (!is_key_monoid_commutative) std::swap(prod, prod_rev);
		}
		lazy = MM::lazy_monoid::op(f, lazy);
		rev = flip != rev;
	}
	
	void update() {
		subtree_size = size(left) + 1 + size(right);
		
		prod = key_monoid::op(
				(right ? right->prod : key_monoid::e()), key_monoid::op(
				key,
				(left ? left->prod : key_monoid::e())
			)
		);
		
		if constexpr (!is_key_monoid_commutative) {
		prod_rev = key_monoid::op(
				(left ? left->prod_rev : key_monoid::e()), key_monoid::op(
				key,
				(right ? right->prod_rev : key_monoid::e())
			)
		);
		}
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
};

template <class T>
using persistent_randomized_binary_search_tree_node = randomized_binary_search_tree_node<T, true>;
template <Monoid M>
using persistent_foldable_randomized_binary_search_tree_node = foldable_randomized_binary_search_tree_node<M, true>;
template <MapMonoid MM>
using persistent_lazy_randomized_binary_search_tree_node = lazy_randomized_binary_search_tree_node<MM, true>;
template <MapMonoid MM>
using persistent_reversible_randomized_binary_search_tree_node = reversible_randomized_binary_search_tree_node<MM, true>;

} // namespace stk;







template <typename K, typename V>
struct BinaryTreeMapNode {
	using node_type = BinaryTreeMapNode;
	using key_type = K;
	using val_type = V;
	using node_ptr_type = std::shared_ptr<node_type>;
	key_type key;
	val_type val;
	node_ptr_type left, right;
	int64_t subtree_size;
	
	//constexpr BinaryTreeMapNode() : key(K()), val(V()), left(nullptr), right(nullptr), subtree_size(0) {}
	explicit BinaryTreeMapNode(const key_type& x) : key(x), val(V()), left(nullptr), right(nullptr), subtree_size(1) {}
	~BinaryTreeMapNode() = default;
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
	inline void update() { subtree_size = 1 + size(left) + size(right); }
};
