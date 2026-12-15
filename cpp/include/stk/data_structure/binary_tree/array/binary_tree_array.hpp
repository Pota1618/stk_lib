#pragma once

#include <cassert>

#include "../internal/binary_tree_concepts.hpp"
#include "../internal/binary_tree_iterator.hpp"

namespace stk {

template <binary_tree_concept Tree>
class binary_tree_array {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using key_type = node_type::key_type;
    using iterator_type = const_binary_tree_iterator<binary_tree_array>;
    
protected:
    friend class internal::binary_tree_root_access;
    node_ptr_type root;

public:
    binary_tree_array() : root(nullptr) {}
    explicit binary_tree_array(node_ptr_type root) : root(root) {}
    explicit binary_tree_array(const std::vector<key_type>& vec) : root(nullptr) {
        root = build(vec, 0, (int64_t)vec.size());
    }
    
    int64_t size() const { return node_type::size(root); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
    
    key_type get(int64_t idx) {
        assert(0 <= idx && idx < size());
        return tree_type::get(root, idx)->key;
    }
    
    const key_type& get(int64_t idx) const {
        assert(0 <= idx && idx < size());
        node_ptr_type node = tree_type::get(root, idx);
        return node->key;
    }
    
    iterator_type insert(int64_t idx, const key_type& x) {
        assert(0 <= idx && idx <= size());
        auto [l, r] = tree_type::split(root, idx);
        l = tree_type::merge(l, std::make_shared<node_type>(x));
        root = tree_type::merge(l, r);
        return iterator_type(idx, this);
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
