#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "internal/binary_tree_root_access.hpp"
#include "binary_tree_map.hpp"

namespace stk {

template <persistent_binary_tree_concept Tree>
class persistent_binary_tree_map {
public:
    using tree_type = Tree;
    using node_type = Tree::node_type;
    using node_ptr_type = Tree::node_ptr_type;
    using pair_type = node_type::key_type;
    using key_type = pair_type::first_type;
    using value_type = pair_type::second_type;
    
    using iterator_type = const_binary_tree_iterator<persistent_binary_tree_map>;

private:
    friend class internal::binary_tree_root_access;
    node_ptr_type root;
    static inline binary_tree_map<Tree> tree;
    
public:
    persistent_binary_tree_map() : root(nullptr) {}
    explicit persistent_binary_tree_map(const node_ptr_type new_root) : root(new_root) {}
    
    int64_t size() const { return node_type::size(root); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
    
    iterator_type lower_bound(const key_type& x) const {
        set_root(tree, root);
        auto it = tree.lower_bound(x);
        return iterator_type(it.get_idx(), this);
    }
    
    const value_type& at(const key_type& key) const {
        set_root(tree, root);
        return tree.at(key);
    }
    
    persistent_binary_tree_map insert(const pair_type& p) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.insert(p);
        return persistent_binary_tree_map(get_root(tree));
    }
    
    persistent_binary_tree_map erase(const key_type& x) const {
        set_root(tree, node_type::duplicate_node(root));
        tree.erase(x);
        return persistent_binary_tree_map(get_root(tree));
    }
    
    persistent_binary_tree_map set(const key_type& key, const value_type& val) const {
        set_root(tree, node_type::duplicate_node(root));
        tree[key] = val;
        return persistent_binary_tree_map(get_root(tree));
    }

};

} // namespace stk
