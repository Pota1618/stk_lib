#pragma once

#include "../internal/BinaryTreeConcepts.hpp"
#include "../Array/BinaryTreeArray.hpp"

template <PersistentBinaryTreeConcept Tree>
class PersistentBinaryTreeArray {
public:
    using tree_type = Tree;
    using key_type = tree_type::key_type;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
private:
    node_ptr_type root;
    static inline BinaryTreeArray<Tree> tree;
public:
    struct Iterator {
		int64_t idx;
		const PersistentBinaryTreeArray* ptr;
		
		Iterator(int64_t _idx, const PersistentBinaryTreeArray* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};
    
    PersistentBinaryTreeArray() : root(nullptr) {}
    explicit PersistentBinaryTreeArray(node_ptr_type new_root) : root(new_root) {}
    
    int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
    key_type get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
    
    PersistentBinaryTreeArray insert(int64_t idx, const key_type& x) const {
        tree.set_root(root);
        tree.insert(idx, x);
        return PersistentBinaryTreeArray(tree.get_root());
    }
    
    PersistentBinaryTreeArray erase(int64_t idx) const {
        tree.set_root(root);
        tree.erase(idx);
        return PersistentBinaryTreeArray(tree.get_root());
    }
};
