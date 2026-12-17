#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "binary_tree_set.hpp"

namespace stk {

template <persistent_binary_tree_concept Tree, bool AllowMulti = false>
class persistent_binary_tree_set : private internal::binary_tree_root_access {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using key_type = node_type::key_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using iterator_type = const_binary_tree_iterator<persistent_binary_tree_set>;
private:
    friend class internal::binary_tree_root_access;
    
    node_ptr_type root;
    static inline binary_tree_set<Tree, AllowMulti> tree;
public:
    persistent_binary_tree_set() : root(nullptr) {}
    explicit persistent_binary_tree_set(node_ptr_type new_root) : root(new_root) {}
    explicit persistent_binary_tree_set(const std::set<key_type>& st) {
        root = get_root(binary_tree_set<Tree>(st));
    }
    
    int64_t size() const { return node_type::size(root); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
    
    persistent_binary_tree_set insert(const key_type& key) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.insert(key);
        return persistent_binary_tree_set(get_root(tree));
    }
    
    persistent_binary_tree_set erase(const key_type& key) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase(key);
        return persistent_binary_tree_set(get_root(tree));
    }
    
    persistent_binary_tree_set erase(const iterator_type& it) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase_index(it.get_idx());
        return persistent_binary_tree_set(get_root(tree));
    }
    
    persistent_binary_tree_set erase(const key_type& lx, const key_type& rx) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase(lx, rx);
        return persistent_binary_tree_set(get_root(tree));
    }
    
    persistent_binary_tree_set erase_index(std::int64_t idx) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase_index(idx);
        return persistent_binary_tree_set(get_root(tree));
    }
    
    persistent_binary_tree_set erase_index(std::int64_t l, std::int64_t r) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase_index(l, r);
        return persistent_binary_tree_set(get_root(tree));
    }
    
    key_type get(std::int64_t k) {
        set_root(tree, node_type::duplicate_node(root));
        return tree_type::get(tree, k)->key;
    }
    
    const key_type& get(std::int64_t k) const {
        set_root(tree, node_type::duplicate_node(root));
        return tree_type::get(tree, k)->key;
    }
    
    iterator_type lower_bound(const key_type& x) const {
        set_root(tree, root);
        auto it = tree.lower_bound(x);
        return iterator_type(it.get_idx(), this);
    }
    
    iterator_type upper_bound(const key_type& x) const {
        set_root(tree, root);
        auto it = tree.upper_bound(x);
        return iterator_type(it.get_idx(), this);
    }
    
    std::int64_t count(const key_type& x) const {
        set_root(tree, root);
        return tree.count(x);
    }
    
    std::int64_t count(const key_type& lx, const key_type& rx) const {
        set_root(tree, root);
        return tree.count(lx, rx);
    }
    
    iterator_type find(const key_type& x) {
        set_root(tree, root);
        auto it = tree.lower_bound(x);
        const key_type& val = *it;
        if(it == end() || ((val < x) || (x < val))) return end();
		else return iterator_type(it.get_index(), this);
    }
    
    // key をモノイドとしたときの l 以上 r 以下の要素すべての積
    key_type prod(const key_type& lx, const key_type& rx) const 
    requires foldable_binary_tree_concept<Tree> {
		set_root(tree, node_type::duplicate_node(root));
		return tree.prod(lx, rx);
    }
};

template <binary_tree_concept Tree>
using persistent_binary_tree_multiset = persistent_binary_tree_set<Tree, true>;

} // namespace stk
