#pragma once

#include <concepts>
#include <cstdint>
#include <utility>

#include "binary_tree_node_concepts.hpp"

namespace stk {

template <class Tree> 
concept binary_tree_concept = requires (
	typename Tree::node_type node_type,
	typename Tree::node_ptr_type ptr_type
) {
	requires binary_tree_node_concept<decltype(node_type)>;
	
	{ Tree::enable_path_copying } -> std::convertible_to<bool>;
	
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
concept foldable_binary_tree_concept = 
binary_tree_concept<Tree> && foldable_binary_tree_node_concept<typename Tree::node_type>;

template <class Tree>
concept reversible_binary_tree_concept = 
binary_tree_concept<Tree> && reversible_binary_tree_node_concept<typename Tree::node_type>;

template <class Tree>
concept lazy_binary_tree_concept = 
foldable_binary_tree_concept<Tree> && lazy_binary_tree_node_concept<typename Tree::node_type>;

template <class Tree>
concept reversible_lazy_binary_tree_concept = 
reversible_binary_tree_concept<Tree> && lazy_binary_tree_concept<Tree>;

template <class Tree>
concept persistent_binary_tree_concept = 
binary_tree_concept<Tree> && Tree::enable_path_copying;

template <class Tree>
concept persistent_foldable_binary_tree_concept = 
foldable_binary_tree_concept<Tree> && Tree::enable_path_copying;

template <class Tree>
concept persistent_lazy_binary_tree_concept = 
lazy_binary_tree_concept<Tree> && Tree::enable_path_copying;

template <class Tree>
concept persistent_reversible_lazy_binary_tree_concept = 
reversible_lazy_binary_tree_concept<Tree> && Tree::enable_path_copying;

} // namespace stk
