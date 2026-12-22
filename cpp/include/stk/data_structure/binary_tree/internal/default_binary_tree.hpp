#pragma once

// // #define STK_DEFAULT_TREE_RBST
// #define STK_DEFAULT_TREE_AVL
// // #define STK_DEFAULT_TREE_RED_BLACK

// #if defined(STK_DEFAULT_TREE_AVL)
 	// #include "../tree/avl_tree.hpp"
// #elif defined(STK_DEFAULT_TREE_RBST)
	#include "../tree/randomized_tree.hpp"
// #endif

namespace stk::internal {

// #if defined(STK_DEFAULT_TREE_AVL)

	// default binary tree nodes
	// template <class T>
	// using default_tree_node = avl_tree_node<T>;

	// template <monoid_concept M>
	// using default_foldable_tree_node = foldable_avl_tree_node<M>;

	// template <map_monoid_concept MM>
	// using default_lazy_tree_node = lazy_avl_tree_node<MM>;

	// template <map_monoid_concept MM>
	// using default_reversible_lazy_tree_node = reversible_lazy_avl_tree_node<MM>;

	// // default tree
	// template <binary_tree_node_concept Node, class Allocator>
	// using basic_default_tree = basic_avl_tree<Node, Allocator>;

// #endif

	// default binary tree nodes
	template <class T>
	using default_tree_node = randomized_tree_node<T>;

	template <monoid_concept M>
	using default_foldable_tree_node = foldable_randomized_tree_node<M>;

	template <map_monoid_concept MM>
	using default_lazy_tree_node = lazy_randomized_tree_node<MM>;

	template <map_monoid_concept MM>
	using default_reversible_lazy_tree_node = reversible_lazy_randomized_tree_node<MM>;

	// default tree
	template <binary_tree_node_concept Node, class Allocator>
	using basic_default_tree = basic_randomized_tree<Node, Allocator>;

// default allocators
template <binary_tree_node_concept Node>
using default_allocator = unique_allocator<Node>;

template <binary_tree_node_concept Node>
using default_persistent_allocator = reference_counting_allocator<Node>;
	
// non-persistent trees
template <class T>
using default_tree = basic_default_tree<
	default_tree_node<T>,
	default_allocator<default_tree_node<T>>
>;

template <monoid_concept M>
using default_foldable_tree = basic_default_tree<
	default_foldable_tree_node<M>,
	default_allocator<default_foldable_tree_node<M>>
>;

template <map_monoid_concept MM>
using default_lazy_tree = basic_default_tree<
	default_lazy_tree_node<MM>,
	default_allocator<default_lazy_tree_node<MM>>
>;

template <map_monoid_concept MM>
using default_reversible_lazy_tree = basic_default_tree<
	default_reversible_lazy_tree_node<MM>,
	default_allocator<default_reversible_lazy_tree_node<MM>>
>;

// persistent trees
template <class T>
using default_persistent_tree = basic_default_tree<
	default_tree_node<T>,
	default_persistent_allocator<default_tree_node<T>>
>;

template <monoid_concept M>
using default_persistent_foldable_tree = basic_default_tree<
	default_foldable_tree_node<M>,
	default_persistent_allocator<default_foldable_tree_node<M>>
>;

template <map_monoid_concept MM>
using default_persistent_lazy_tree = basic_default_tree<
	default_lazy_tree_node<MM>,
	default_persistent_allocator<default_lazy_tree_node<MM>>
>;

template <map_monoid_concept MM>
using default_persistent_reversible_lazy_tree = basic_default_tree<
	default_reversible_lazy_tree_node<MM>,
	default_persistent_allocator<default_reversible_lazy_tree_node<MM>>
>;

} // namespace stk::internal



