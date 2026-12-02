#pragma once

#include <cassert>
#include "BinaryTreeArray.hpp"
#include "stk/Math/AlgebraicStructureConcepts.hpp"

template <LazyBinaryTreeConcept Tree>
class LazyBinaryTreeArray : public BinaryTreeArray<Tree> {
protected:
	using Base = BinaryTreeArray<Tree>;
	using tree_type = Tree;
	using key_type = tree_type::key_type;
	using lazy_type = tree_type::lazy_type;
	using node_type = tree_type::node_type;
	using node_ptr_type = std::shared_ptr<typename tree_type::node_type>;
	using Base::root;
public:
	LazyBinaryTreeArray() : Base() {}
	explicit LazyBinaryTreeArray(node_ptr_type root) : Base(root) {}
	explicit LazyBinaryTreeArray(const std::vector<key_type>& vec) : Base(vec) {}

	using Base::size;

	void reverse(int64_t l, int64_t r) requires Commutative<typename node_type::key_monoid> {
		if(l == r) return;
		assert(l < r && 0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		nm->map(node_type::lazy_monoid::e(), true);
		root = tree_type::merge(tree_type::merge(nl, nm), nr);
	}
	
	void apply(int64_t l, int64_t r, const lazy_type& f) {
		if(l >= r) return;
		assert(0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		nm->map(f, false);
		root = tree_type::merge(tree_type::merge(nl, nm), nr);
	}
	
	key_type prod(int64_t l, int64_t r) {
		if(l >= r) return node_type::key_monoid::e();
		assert(0 <= l && l < size() && 0 < r && r <= size());
		auto [nl, nm] = tree_type::split(root, l);
		auto [nt, nr] = tree_type::split(nm, r-l);
		auto res = nt->prod;
		root = tree_type::merge(tree_type::merge(nl, nt), nr);
		return res;
	}
};
