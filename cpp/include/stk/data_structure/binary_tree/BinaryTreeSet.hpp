#pragma once

#include <cassert>
#include <memory>
#include "BinaryTreeConcepts.hpp"

template <binary_tree_concept Tree>
class BinaryTreeSet {
public:
	using tree_type = Tree;
	using key_type = Tree::key_type;
	using node_type = Tree::node_type;
	using node_ptr_type = Tree::node_ptr_type;
	node_ptr_type root;
public:
	struct Iterator {
		int64_t idx;
		const BinaryTreeSet* ptr;
		
		Iterator(int64_t _idx, const BinaryTreeSet* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		const key_type& operator*() const { return ptr->get(idx); }
	};

	BinaryTreeSet() : root(nullptr) {}
	
	int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
	Iterator insert(const key_type& key) {
		Iterator res = lower_bound(key);
		if(res == end() || *res != key) {
			root = tree_type::insert(root, res.idx, std::make_shared<node_type>(key));
		}
		return res;
	}
	
	void erase(const key_type& key) {
		Iterator it = lower_bound(key);
		if(it != end() && *it == key) {
			root = tree_type::erase(root, it.idx);
		}
	}
	
	const key_type& get(int64_t k) const {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
	
	Iterator lower_bound(const key_type& key) const {
		int64_t idx = lower_bound(this->root, key);
		return idx == node_type::size(this->root) ? end() : Iterator(idx, this);
	}
	
	Iterator upper_bound(const key_type& key) const {
		Iterator it = lower_bound(key);
		if(it == end() || *it != key) return it;
		else { ++it; return it; }
	}
	
	int64_t count(const key_type& key) const {
		Iterator it = lower_bound(key);
		return it != end() && *it == key;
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
