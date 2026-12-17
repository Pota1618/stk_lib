#pragma once

#include <cassert>
#include "../internal/binary_tree_concepts.hpp"
#include "../array/lazy_binary_tree_array.hpp"

namespace stk {

template <persistent_lazy_binary_tree_concept Tree>
class persistent_lazy_binary_tree_array : private internal::binary_tree_root_access {
public:
	using tree_type = Tree;
	using node_type = tree_type::node_type;
	using node_ptr_type = std::shared_ptr<typename tree_type::node_type>;
	using key_type = node_type::key_type;
	using lazy_type = node_type::lazy_type;
	using iterator_type = const_binary_tree_iterator<persistent_lazy_binary_tree_array>;
	
private:
	friend class internal::binary_tree_root_access;
	node_ptr_type root;
	static inline lazy_binary_tree_array<Tree> tree;
	
public:
	persistent_lazy_binary_tree_array() : root(nullptr) {}
	explicit persistent_lazy_binary_tree_array(node_ptr_type new_root) : root(new_root) {}
	explicit persistent_lazy_binary_tree_array(const std::vector<key_type>& vec) : root(nullptr) {
		root = get_root(lazy_binary_tree_array<Tree>(vec));
	}
	
	int64_t size() const { return node_type::size(root); }
	iterator_type begin() const { return iterator_type(0, this); }
	iterator_type end() const { return iterator_type(size(), this); }
	
	key_type get(int64_t idx) {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
	
	const key_type& get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
	
	persistent_lazy_binary_tree_array reverse(int64_t l, int64_t r) const requires reversible_binary_tree_concept<tree_type> {
		set_root(tree, tree_type::duplicate_node(root));
		tree.reverse(l, r);
		return persistent_lazy_binary_tree_array(get_root(tree));
	}
	
	persistent_lazy_binary_tree_array apply(int64_t l, int64_t r, const lazy_type& f) const {
		set_root(tree, tree_type::duplicate_node(root));
		tree.apply(l, r, f);
		return persistent_lazy_binary_tree_array(get_root(tree));
	}
	
	key_type prod(int64_t l, int64_t r) const {
		set_root(tree, tree_type::duplicate_node(root));
		return tree.prod(l, r);
	}
	
	persistent_lazy_binary_tree_array insert(int64_t idx, const key_type& x) const {
		set_root(tree, tree_type::duplicate_node(root));
		tree.insert(idx, x);
		return persistent_lazy_binary_tree_array(get_root(tree));
	}
	
	persistent_lazy_binary_tree_array erase(int64_t idx) const {
		set_root(tree, tree_type::duplicate_node(root));
		tree.erase(idx);
		return persistent_lazy_binary_tree_array(get_root(tree));
	}
	
	persistent_lazy_binary_tree_array set(int64_t idx, const key_type& x) const {
		set_root(tree, tree_type::duplicate_node(root));
		tree.set(idx, x);
		return persistent_lazy_binary_tree_array(get_root(tree));
	}
	
	persistent_lazy_binary_tree_array duplicate() const {
		return persistent_lazy_binary_tree_array(tree_type::duplicate_node(root));
	}
	
	std::pair<persistent_lazy_binary_tree_array, persistent_lazy_binary_tree_array> split(int64_t k) const {
		assert(0 <= k && k <= node_type::size(root));
		auto [l, r] = tree_type::split(tree_type::duplicate_node(root), k);
		return std::make_pair(persistent_lazy_binary_tree_array(l), persistent_lazy_binary_tree_array(r));
	}
	
	persistent_lazy_binary_tree_array merge(const persistent_lazy_binary_tree_array& r) const {
		auto new_root = tree_type::merge(tree_type::duplicate_node(root), tree_type::duplicate_node(r.root));
		return persistent_lazy_binary_tree_array(new_root);
	}
	
	persistent_lazy_binary_tree_array copy(const persistent_lazy_binary_tree_array& src, int64_t src_l, int64_t dst_l, int64_t len) const {
		assert(0 <= src_l && src_l + len <= src.size());
		assert(0 <= dst_l && dst_l + len <= this->size());
		
		persistent_lazy_binary_tree_array sl, sm, sr, dl, dm, dr;
		std::tie(sl, sm) = src.split(src_l);
		std::tie(sm, sr) = sm.split(len);
		std::tie(dl, dm) = this->split(dst_l);
		std::tie(dm, dr) = dm.split(len);
		
		return dl.merge(sm).merge(dr);
	}
};

} // namespace stk
