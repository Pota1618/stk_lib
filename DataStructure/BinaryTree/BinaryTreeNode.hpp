#pragma once

#include <memory>

#include "stk/Math/Monoid.hpp"
#include "BinaryTreeNodeConcept.hpp"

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

// Enable path copying for full persistency
template <MapMonoid MM, bool ENABLE_PATH_COPYING = false>
struct LazyBinaryTreeNode {
	using node_type = LazyBinaryTreeNode;
	using node_ptr_type = std::shared_ptr<node_type>;
	using key_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	static constexpr bool enable_path_copying = ENABLE_PATH_COPYING;
	
	node_ptr_type left, right;
	int64_t subtree_size;
	bool rev;
	
	key_type key, prod;
	lazy_type lazy;
	
	LazyBinaryTreeNode() : 
		left(nullptr), right(nullptr), subtree_size(1), rev(false),
		key(key_monoid::e()), prod(key_monoid::e()), lazy(lazy_monoid::e()) {}
	explicit LazyBinaryTreeNode(const key_type& x) : 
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
		if(flip) swap(left, right);
		lazy = MM::lazy_monoid::op(f, lazy);
		rev = flip != rev;
	}
	
	void update() {
		subtree_size = 1;
		subtree_size += (left ? left->subtree_size : 0);
		subtree_size += (right ? right->subtree_size : 0);
		prod = key_monoid::op(
			(left ? left->prod : MM::data_monoid::e()), key_monoid::op(
				key,
				(right ? right->prod : MM::data_monoid::e())
			)
		);
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) {
		if constexpr (enable_path_copying) 
			return (node ? std::make_shared<node_type>(*node) : nullptr);
		else
			return node;
	}
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
};

static_assert(BinaryTreeNodeConcept<BinaryTreeNode<int>>);
static_assert(LazyBinaryTreeNodeConcept<LazyBinaryTreeNode<RangeAffineRangeSum<int>, false>>);
