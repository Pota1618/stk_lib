#pragma once

#include <cassert>
#include "BinaryTreeConcept.hpp"

template <LazyBinaryTreeConcept Tree>
class LazyBinaryTreeArray {
private:
	using key_type = Tree::key_type;
	using lazy_type = Tree::lazy_type;
	using node_type = Tree::node_type;
	using node_ptr_type = std::shared_ptr<typename Tree::node_type>;
	node_ptr_type root;
public:
	struct Iterator {
		int64_t idx;
		const LazyBinaryTreeArray* ptr;
		
		Iterator(int64_t _idx, const LazyBinaryTreeArray* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};

	LazyBinaryTreeArray() : root(nullptr) {}
	
	int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
	key_type get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = Tree::get(root, idx);
		return node->key;
	}
	
	void reverse(int64_t l, int64_t r) {
		if(l == r) return;
		assert(l < r && 0 <= l && l < size() && 0 < r && r <= size());
		auto [nl, nm] = Tree::split(root, l);
		auto [nt, nr] = Tree::split(nm, r-l);
		nt->map(node_type::lazy_monoid::e(), true);
		root = Tree::merge(Tree::merge(nl, nt), nr);
	}
	
	void apply(int64_t l, int64_t r, const lazy_type& f) {
		if(l >= r) return;
		assert(0 <= l && l < size() && 0 < r && r <= size());
		
		auto [nl, nm] = Tree::split(root, l);
		auto [nt, nr] = Tree::split(nm, r-l);
		nt->map(f, false);
		root = Tree::merge(Tree::merge(nl, nt), nr);
	}
	
	key_type prod(int64_t l, int64_t r) {
		if(l >= r) return node_type::key_monoid::e();
		assert(0 <= l && l < size() && 0 < r && r <= size());
		auto [nl, nm] = Tree::split(root, l);
		auto [nt, nr] = Tree::split(nm, r-l);
		auto res = nt->prod;
		root = Tree::merge(Tree::merge(nl, nt), nr);
		return res;
	}
	
	Iterator insert(int64_t idx, const key_type& x) {
		assert(0 <= idx && idx <= size());
		auto [l, r] = Tree::split(root, idx);
		l = Tree::merge(l, std::make_shared<node_type>(x));
		root = Tree::merge(l, r);
		return Iterator(idx, this);
	}
	
	void erase(int64_t idx) {
		assert(0 <= idx && idx < size());
		auto [l, m] = Tree::split(root, idx);
		auto [t, r] = Tree::split(m, 1);
		root = Tree::merge(l, r);
	}
};
