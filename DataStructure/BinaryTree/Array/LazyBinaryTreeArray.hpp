#pragma once

#include <cassert>
#include "BinaryTreeArray.hpp"

template <LazyBinaryTreeConcept Tree>
class LazyBinaryTreeArray : public BinaryTreeArray<Tree> {
public:
	using Base = BinaryTreeArray<Tree>;
	using tree_type = Tree;
	using key_type = tree_type::key_type;
	using lazy_type = tree_type::lazy_type;
	using node_type = tree_type::node_type;
	using node_ptr_type = std::shared_ptr<typename tree_type::node_type>;
private:
	using Base::root;
public:
	LazyBinaryTreeArray() : Base() {}
	explicit LazyBinaryTreeArray(node_ptr_type root) : Base(root) {}
	explicit LazyBinaryTreeArray(const std::vector<key_type>& vec) : Base(vec) {}

	using Base::size;

	void reverse(int64_t l, int64_t r) requires ReversibleBinaryTreeConcept<tree_type> {
		if(l == r) return;
		assert(l < r && 0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(node_type::duplicate_node(root), l);
		std::tie(nm, nr) = tree_type::split(node_type::duplicate_node(nm), r-l);
		
		nm->map(node_type::lazy_monoid::e(), true);
		
		root = tree_type::merge(tree_type::merge(node_type::duplicate_node(nl), node_type::duplicate_node(nm)), node_type::duplicate_node(nr));
	}
	
	void apply(int64_t l, int64_t r, const lazy_type& f) {
		if(l >= r) return;
		assert(0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(node_type::duplicate_node(root), l);
		std::tie(nm, nr) = tree_type::split(node_type::duplicate_node(nm), r-l);
		
		if constexpr (ReversibleBinaryTreeConcept<tree_type>) 
			nm->map(f, false);
		else
			nm->map(f);
		
		root = tree_type::merge(tree_type::merge(node_type::duplicate_node(nl), node_type::duplicate_node(nm)), node_type::duplicate_node(nr));
	}
};
