#pragma once

#include <concepts>
#include <cstdint>
#include <utility>

#include "BinaryTreeNodeConcepts.hpp"

template <class Tree> 
concept BinaryTreeConcept = requires (
	typename Tree::key_type key_type,
	typename Tree::node_type node_type,
	typename Tree::node_ptr_type ptr_type
) {
	requires BinaryTreeNodeConcept<decltype(node_type)>;
	
	// node_ptr merge(ptr l, ptr r)
	{ Tree::merge(ptr_type, ptr_type) } -> std::same_as<decltype(ptr_type)>;
	
	// pair<node_ptr, node_ptr> split(node_ptr root, ll num_left);
	{ Tree::split(ptr_type, std::declval<int64_t>()) } 
		-> std::same_as<typename std::pair<decltype(ptr_type), decltype(ptr_type)>>;
		
	// node_ptr insert(root, idx, node)
	{ Tree::insert(ptr_type, std::declval<int64_t>(), ptr_type) } -> std::same_as<decltype(ptr_type)>;
	
	// node_ptr erase(root, idx)
	{ Tree::erase(ptr_type, std::declval<int64_t>()) } -> std::same_as<decltype(ptr_type)>;
	
	// node_ptr get(root, idx)
	{ Tree::get(ptr_type, std::declval<int64_t>()) } -> std::same_as<decltype(ptr_type)>;
};

template <class Tree>
concept FoldableBinaryTreeConcept = BinaryTreeConcept<Tree> && 
requires (
	Tree::Node::node_type node,
	typename Tree::key_monoid key_monoid,
	typename Tree::key_type key_type
) {
	requires std::same_as<decltype(node.prod), decltype(key_type)>; 
};

template <class Tree>
concept ReversibleBinaryTreeConcept = 
BinaryTreeConcept<Tree> && requires (Tree::node_type node) {
	requires std::same_as<decltype(node.rev), bool>;
};

template <class Tree>
concept LazyBinaryTreeConcept = 
BinaryTreeConcept<Tree> && requires {
	typename Tree::lazy_type;
	requires LazyBinaryTreeNodeConcept<typename Tree::node_type>;
};

template <class Tree>
concept ReversibleLazyBinaryTreeConcept = ReversibleBinaryTreeConcept<Tree> && LazyBinaryTreeConcept<Tree>;

template <class Tree>
concept PersistentBinaryTreeConcept = BinaryTreeConcept<Tree> && requires {
	requires PersistentBinaryTreeNodeConcept<typename Tree::node_type>;
	requires Tree::node_type::enable_path_copying;
};

template <class Tree>
concept PersistentLazyBinaryTreeConcept = PersistentBinaryTreeConcept<Tree> && LazyBinaryTreeConcept<Tree> && requires {
	requires PersistentLazyBinaryTreeNodeConcept<typename Tree::node_type>;
};

template <class Tree>
concept PersistentReversibleLazyBinaryTreeConcept = 
PersistentBinaryTreeConcept<Tree> && ReversibleLazyBinaryTreeConcept<Tree>;
