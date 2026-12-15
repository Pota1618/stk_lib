#pragma once

#include <cassert>
#include "binary_tree_array.hpp"

namespace stk {

template <lazy_binary_tree_concept Tree>
class lazy_binary_tree_array : public binary_tree_array<Tree> {
public:
	using Base = binary_tree_array<Tree>;
	using tree_type = Tree;
	using node_type = tree_type::node_type;
	using node_ptr_type = std::shared_ptr<typename tree_type::node_type>;
	using key_type = node_type::key_type;
	using lazy_type = node_type::lazy_type;
	using iterator_type = Base::iterator_type;
	
public:
	lazy_binary_tree_array() : Base() {}
	explicit lazy_binary_tree_array(node_ptr_type root) : Base(std::move(root)) {}
	explicit lazy_binary_tree_array(const std::vector<key_type>& vec) : Base(vec) {}

	using Base::size;

	void reverse(int64_t l, int64_t r) requires reversible_binary_tree_concept<tree_type> {
		if(l == r) return;
		assert(l < r && 0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(this->root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		
		nm->map(node_type::lazy_monoid::e(), true);
		
		this->root = tree_type::merge(tree_type::merge(nl, nm), nr);
	}
	
	void apply(int64_t l, int64_t r, const lazy_type& f) {
		if(l >= r) return;
		assert(0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(this->root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		
		if constexpr (reversible_binary_tree_concept<tree_type>) 
			nm->map(f, false);
		else
			nm->map(f);
		
		this->root = tree_type::merge(tree_type::merge(nl, nm), nr);
	}
};

} // namespace stk
