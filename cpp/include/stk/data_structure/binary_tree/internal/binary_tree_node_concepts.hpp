#pragma once

#include <functional>
#include <memory>

namespace stk {

template <class Node>
concept binary_tree_node_concept = requires (
	Node::node_type node, 
	Node::node_ptr_type node_ptr, 
	typename Node::key_type key_type 
) {
	requires std::same_as<decltype(node.key), decltype(key_type)>;
	requires std::same_as<decltype(node.left), decltype(node_ptr)>;
	requires std::same_as<decltype(node.right), decltype(node_ptr)>;
	requires std::same_as<decltype(node.subtree_size), int64_t>;
	{ Node::size(node_ptr) } -> std::same_as<int64_t>;
	{ Node::enable_path_copying } -> std::convertible_to<bool>;
	{ node.update() } -> std::same_as<void>;
};

template <class Node>
concept reversible_binary_tree_node_concept = binary_tree_node_concept<Node> &&
requires (Node node) { 
	requires std::same_as<decltype(node.rev), bool>;
	{ Node::is_key_monoid_commutative } -> std::convertible_to<bool>;
	requires ( 
		Node::is_key_monoid_commutative != 
		requires (Node node) { node.prod_rev; }
	);
};

template <class Node>
concept foldable_binary_tree_node_concept = binary_tree_node_concept<Node> && 
requires (
	Node::node_type node,
	typename Node::key_monoid key_monoid,
	typename Node::key_type key_type
) {
	requires std::same_as<decltype(node.prod), decltype(key_type)>;
};

template <class Node>
concept lazy_binary_tree_node_concept = foldable_binary_tree_node_concept<Node> &&
requires (
	Node::node_type node,
	typename Node::lazy_monoid lazy_monoid,
	typename Node::lazy_type lazy_type
) {
	requires std::same_as<decltype(node.lazy), decltype(lazy_type)>;
	{ node.propagate() } -> std::same_as<void>;
	requires (
		requires { { node.map(lazy_type) } -> std::same_as<void>; } ||
		requires { { node.map(lazy_type, std::declval<bool>()) } -> std::same_as<void>; }
	);
};

template <class Node>
concept path_copying_binary_tree_node_concept = 
binary_tree_node_concept<Node> && Node::enable_path_copying &&
requires (Node::node_ptr_type node_ptr) {
	{ Node::duplicate_node(node_ptr) } -> std::same_as<typename Node::node_ptr_type>; 
};

} // namespace stk
