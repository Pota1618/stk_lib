#pragma once

#include "../array/binary_tree_array.hpp"
#include "../internal/binary_tree_concepts.hpp"

namespace stk {

template <persistent_binary_tree_concept Tree>
class persistent_binary_tree_array : private internal::binary_tree_root_access {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using key_type = node_type::key_type;
    using iterator_type = const_binary_tree_iterator<persistent_binary_tree_array>;
    
private:
    friend class internal::binary_tree_root_access;
    node_ptr_type root;
    static inline binary_tree_array<Tree> tree;
    
public:
    persistent_binary_tree_array() : root(nullptr) {}
    explicit persistent_binary_tree_array(node_ptr_type new_root) : root(new_root) {}
    explicit persistent_binary_tree_array(const std::vector<key_type>& vec) : root(nullptr) {
        root = get_root(binary_tree_array<Tree>(vec));
    }
    
    int64_t size() const { return node_type::size(root); }
	iterator_type begin() const { return iterator_type(0, this); }
	iterator_type end() const { return iterator_type(size(), this); }
	
    key_type get(int64_t idx) {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
    
    const key_type& get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
    
    persistent_binary_tree_array insert(int64_t idx, const key_type& x) const {
        set_root(tree, tree_type::duplicate_node(root));
        tree.insert(idx, x);
        return persistent_binary_tree_array(get_root(tree));
    }
    
    persistent_binary_tree_array erase(int64_t idx) const {
        set_root(tree, tree_type::duplicate_node(root));
        tree.erase(idx);
        return persistent_binary_tree_array(get_root(tree));
    }
    
    persistent_binary_tree_array set(int64_t idx, const key_type& x) const {
		set_root(tree, tree_type::duplicate_node(root));
        tree.set(idx, x);
        return persistent_binary_tree_array(get_root(tree));
	}
    
    persistent_binary_tree_array merge(const persistent_binary_tree_array& r) const {
        return persistent_binary_tree_array(tree_type::merge(tree_type::duplicate_node(root), tree_type::duplicate_node(r.root)));
    }
    
    std::pair<persistent_binary_tree_array, persistent_binary_tree_array> split(int64_t k) const {
        assert(0 <= k && k <= node_type::size(root));
        auto [nl, nr] = tree_type::split(tree_type::duplicate_node(root), k);
        return std::make_pair(
            persistent_binary_tree_array(nl),
            persistent_binary_tree_array(nr)
        );
    }
    
    key_type prod(int64_t l, int64_t r) const requires foldable_binary_tree_concept<tree_type> {
        set_root(tree, tree_type::duplicate_node(root));
		return tree.prod(l, r);
    }
    
    persistent_binary_tree_array duplicate() const {
		return persistent_binary_tree_array(tree_type::duplicate_node(root));
	}
};

} // namespace stk
