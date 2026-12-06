#pragma once

#include <cassert>

#include "../internal/binary_tree_concepts.hpp"

namespace stk {

template <binary_tree_concept Tree>
class binary_tree_array {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using key_type = node_type::key_type;
protected:
    node_ptr_type root;
public:
    struct Iterator {
		int64_t idx;
		const binary_tree_array* ptr;
		
		Iterator(int64_t _idx, const binary_tree_array* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};
    
    binary_tree_array() : root(nullptr) {}
    explicit binary_tree_array(node_ptr_type root) : root(root) {}
    explicit binary_tree_array(const std::vector<key_type>& vec) : root(nullptr) {
        root = build(vec, 0, (int64_t)vec.size());
    }
    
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
    
    void set(int64_t idx, const key_type& x) {
        assert(0 <= idx && idx < size());
        node_ptr_type nl, nm, nr;
        std::tie(nl, nm) = tree_type::split(root, idx);
        std::tie(nm, nr) = tree_type::split(nm, 1);
        root = tree_type::merge(nl, tree_type::merge(std::make_shared<node_type>(x), nr));
    }
    
    key_type prod(int64_t l, int64_t r) requires foldable_binary_tree_concept<tree_type> {
        if(l >= r) return node_type::key_monoid::e();
		assert(0 <= l && l < size() && 0 < r && r <= size());
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		auto res = nm->prod;
		root = tree_type::merge(tree_type::merge(nl, nm), nr);
		return res;
    }
    
private:
    node_ptr_type build(const std::vector<key_type>& vec, int64_t l, int64_t r) {
        if(l >= r) return nullptr;
        int64_t mid = l + (r - l) / 2;
        node_ptr_type new_root = std::make_shared<node_type>(vec[mid]);
        new_root->left = build(vec, l, mid);
        new_root->right = build(vec, mid + 1, r);
        new_root->update();
        return new_root;
    }
};

} // namespace stk
