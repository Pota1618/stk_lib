#pragma once

#include "BinaryTreeSet.hpp"

template <typename K, typename V>
struct BinaryTreeMapNode {
	using node_type = BinaryTreeMapNode;
	using key_type = K;
	using val_type = V;
	using node_ptr_type = std::shared_ptr<node_type>;
	key_type key, val;
	node_ptr_type left, right;
	int64_t subtree_size;
	
	//constexpr BinaryTreeMapNode() : key(K()), val(V()), left(nullptr), right(nullptr), subtree_size(0) {}
	explicit BinaryTreeMapNode(const key_type& x) : key(x), val(V()), left(nullptr), right(nullptr), subtree_size(1) {}
	~BinaryTreeMapNode() = default;
	
	inline static int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
	inline void update() { subtree_size = 1 + size(left) + size(right); }
};

template <BinaryTreeConcept Tree>
class BinaryTreeMap {
private:
	using key_type = BinaryTreeSet<Tree>::node_type::key_type;
	using val_type = BinaryTreeSet<Tree>::node_type::val_type;
	BinaryTreeSet<Tree> st;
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
