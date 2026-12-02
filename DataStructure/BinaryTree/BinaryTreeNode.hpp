#pragma once

#include <memory>

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "BinaryTreeNodeConcepts.hpp"

// standard BST node
template <typename T, bool ENABLE_PATH_COPYING = false>
struct BinaryTreeNode {
	using key_type = T;
	using node_type = BinaryTreeNode;
	using node_ptr_type = std::shared_ptr<node_type>;
	key_type key;
	node_ptr_type left, right;
	int64_t subtree_size;
	static constexpr bool enable_path_copying = ENABLE_PATH_COPYING;
	
	constexpr BinaryTreeNode() : key(T()), left(nullptr), right(nullptr), subtree_size(0) {}
	explicit BinaryTreeNode(const key_type& x) : key(x), left(nullptr), right(nullptr), subtree_size(1) {}
	~BinaryTreeNode() = default;
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
	inline void update() { subtree_size = 1 + size(left) + size(right); }

	inline static node_ptr_type duplicate_node(node_ptr_type node) {
		if constexpr (enable_path_copying) 
			return (node ? std::make_shared<node_type>(*node) : nullptr);
		else
			return node;
	}
};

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

// lazy bst node specialization
// Enable path copying for full persistency
template <MapMonoid MM, bool ENABLE_PATH_COPYING>
struct BinaryTreeNode<MM, ENABLE_PATH_COPYING> {
	//static_assert(Commutative<typename MM::data_monoid>);
	using node_type = BinaryTreeNode;
	using node_ptr_type = std::shared_ptr<node_type>;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool is_key_monoid_commutative = Commutative<key_monoid>;
	static constexpr bool enable_path_copying = ENABLE_PATH_COPYING;
	
	node_ptr_type left, right;
	int64_t subtree_size;
	bool rev;
	
	key_type key, prod_l, prod_r;
	lazy_type lazy;
	
	BinaryTreeNode() : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(key_monoid::e()), prod_l(key_monoid::e()), prod_r(key_monoid::e()), lazy(lazy_monoid::e()) {}
	explicit BinaryTreeNode(const key_type& x) : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(x), prod_l(x), prod_r(x), lazy(lazy_monoid::e()) {}
		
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
		prod_l = MM::mapping(MM::power(f, subtree_size), prod_l);
		if constexpr (!is_key_monoid_commutative)
			prod_r = MM::mapping(MM::power(f, subtree_size), prod_r);
		if(flip) {
			std::swap(left, right);
			if constexpr (!is_key_monoid_commutative) std::swap(prod_l, prod_r);
		}
		lazy = MM::lazy_monoid::op(f, lazy);
		rev = flip != rev;
	}
	
	void update() {
		subtree_size = size(left) + 1 + size(right);
		prod_l = key_monoid::op(
				(right ? right->prod_l : MM::data_monoid::e()), key_monoid::op(
				key,
				(left ? left->prod_l : MM::data_monoid::e())
			)
		);
		
		if constexpr (!is_key_monoid_commutative) {
		prod_r = key_monoid::op(
				(left ? left->prod_r : MM::data_monoid::e()), key_monoid::op(
				key,
				(right ? right->prod_r : MM::data_monoid::e())
			)
		);
		}
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) {
		if constexpr (enable_path_copying) 
			return (node ? std::make_shared<node_type>(*node) : nullptr);
		else
			return node;
	}
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
};

template <class T>
using PersistentBinaryTreeNode = BinaryTreeNode<T, true>;
template <MapMonoid MM>
using LazyBinaryTreeNode = BinaryTreeNode<MM, false>;
template <MapMonoid MM>
using PersistentLazyBinaryTreeNode = BinaryTreeNode<MM, true>;
