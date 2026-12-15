#pragma once

#include <functional>
#include "BinaryTreeSet.hpp"

template <binary_tree_concept Tree>
class BinaryTreeMap {
private:
	using key_type = binary_tree_set<Tree>::node_type::key_type;
	using val_type = binary_tree_set<Tree>::node_type::val_type;
	binary_tree_set<Tree> st;
public:
	struct Iterator {
		int64_t idx;
		const BinaryTreeMap* ptr;
		
		Iterator(int64_t _idx, const BinaryTreeMap* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < ptr->st.size()); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		auto operator*() const { 
			auto node = Tree::get(ptr->st.root, idx);
			return std::make_pair(std::cref(node->key), std::ref(node->val));
		}
	};
	
	BinaryTreeMap() : st() {}
	
	int64_t size() { return st.size(); }
	Iterator begin() { return Iterator(0, this); }
	Iterator end() { return Iterator(st.size(), this); }
	
	int64_t count(const key_type& key) { return st.count(key); }
	
	val_type& operator[](const key_type& key) {
		auto it = st.lower_bound(key);
		if(it == st.end() || *it != key) {
			auto it = st.insert(key);
			return Tree::get(st.root, it.idx)->val;
		}
		else {
			return Tree::get(st.root, it.idx)->val;
		}
	}
};
