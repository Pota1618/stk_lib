#pragma once

#include <cassert>

#include "BinaryTreeConcept.hpp"

template <BinaryTreeConcept Tree>
class BinaryTreeArray {
protected:
    using tree_type = Tree;
    using key_type = tree_type::key_type;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    node_ptr_type root;
public:
    struct Iterator {
		int64_t idx;
		const BinaryTreeArray* ptr;
		
		Iterator(int64_t _idx, const BinaryTreeArray* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};
    
    BinaryTreeArray() : root(nullptr) {}
    explicit BinaryTreeArray(node_ptr_type root) : root(root) {}
    
    node_ptr_type get_root() const { return root; }
    void set_root(node_ptr_type new_root) { root = new_root; }
    
    int64_t size() const { return node_type::size(root); }
    Iterator begin() const { return Iterator(0, this); }
    Iterator end() const { return Iterator(size(), this); }
    
    key_type get(int64_t idx) const {
        assert(0 <= idx && idx < size());
        node_ptr_type node = tree_type::get(root, idx);
        return node->key;
    }
    
    Iterator insert(int64_t idx, const key_type& x) {
        assert(0 <= idx && idx <= size());
        auto [l, r] = tree_type::split(root, idx);
        l = tree_type::merge(l, std::make_shared<node_type>(x));
        root = tree_type::merge(l, r);
        return Iterator(idx, this);
    }
    
    void erase(int64_t idx) {
        assert(0 <= idx && idx < size());
        node_ptr_type l, m, r;
        std::tie(l, m) = tree_type::split(root, idx);
        std::tie(m, r) = tree_type::split(m, 1);
        root = tree_type::merge(l, r);
    }
};
