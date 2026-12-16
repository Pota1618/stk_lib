#pragma once

#include <cassert>
#include <memory>
#include <set>

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"

namespace stk {
	
template <binary_tree_concept Tree>
class binary_tree_set {
public:
	using tree_type = Tree;
	using node_type = Tree::node_type;
	using key_type = node_type::key_type;
	using node_ptr_type = Tree::node_ptr_type;
	using iterator_type = const_binary_tree_iterator<binary_tree_set>;
	
private:
	// アクセス用クラスを friend にすることで、アクセス用クラスを継承して root を触れるようになる
	friend class internal::binary_tree_root_access;
	node_ptr_type root;
	
public:
	binary_tree_set() : root(nullptr) {}
	binary_tree_set(const std::set<key_type>& st) {
		for(const auto& x : st) {
			root = tree_type::merge(root, std::make_shared<node_type>(x));
		}
	}
	
	int64_t size() const { return node_type::size(root); }
	iterator_type begin() const { return iterator_type(0, this); }
	iterator_type end() const { return iterator_type(size(), this); }
	
	std::pair<iterator_type, bool> insert(const key_type& key) {
		iterator_type res = lower_bound(key);
		if(res == end() || *res != key) {
			root = tree_type::insert(root, res.get_idx(), std::make_shared<node_type>(key));
			return std::make_pair(res, true);
		}
		return std::make_pair(res, false);
	}
	
	std::int64_t erase(const key_type& key) {
		iterator_type it = lower_bound(key);
		if(it != end() && *it == key) {
			root = tree_type::erase(root, it.get_idx());
			return 1;
		}
		return 0;
	}
	
	key_type get(int64_t k) {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
	
	const key_type& get(int64_t k) const {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
	
	iterator_type lower_bound(const key_type& key) const {
		int64_t idx = lower_bound(this->root, key);
		return idx == node_type::size(this->root) ? end() : iterator_type(idx, this);
	}
	
	iterator_type upper_bound(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if(it == end() || *it != key) return it;
		else { ++it; return it; }
	}
	
	int64_t count(const key_type& key) const {
		iterator_type it = lower_bound(key);
		return it != end() && *it == key;
	}
	
	iterator_type find(const key_type& x) {
		auto it = lower_bound(x);
		if(it == end() || *it != x) return end();
		else return it;
	}
	
private:
	int64_t lower_bound(node_ptr_type tree, const key_type& key) const {
		if(tree == nullptr) return 0;
		
		if(tree->key < key) 
			return node_type::size(tree->left) + lower_bound(tree->right, key) + 1;
		else
			return lower_bound(tree->left, key);
	}
};

} // namespace stk
