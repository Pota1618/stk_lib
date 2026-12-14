#pragma once

#include "../internal/binary_tree_concepts.hpp"
#include "../array/binary_tree_array.hpp"

namespace stk {

template <persistent_binary_tree_concept Tree>
class persistent_binary_tree_array {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using key_type = node_type::key_type;
private:
    node_ptr_type root;
    static inline binary_tree_array<Tree> tree;
public:
    struct Iterator {
		int64_t idx;
		const persistent_binary_tree_array* ptr;
		
		Iterator(int64_t _idx, const persistent_binary_tree_array* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};
    
    persistent_binary_tree_array() : root(nullptr) {}
    explicit persistent_binary_tree_array(node_ptr_type new_root) : root(new_root) {}
    
    int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
    key_type get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
    
    persistent_binary_tree_array insert(int64_t idx, const key_type& x) const {
        tree.set_root(node_type::duplicate_node(root));
        tree.insert(idx, x);
        return persistent_binary_tree_array(tree.get_root());
    }
    
    persistent_binary_tree_array erase(int64_t idx) const {
        tree.set_root(node_type::duplicate_node(root));
        tree.erase(idx);
        return persistent_binary_tree_array(tree.get_root());
    }
    
    persistent_binary_tree_array set(int64_t idx, const key_type& x) const {
		tree.set_root(node_type::duplicate_node(root));
		tree.set(idx, x);
		return persistent_binary_tree_array(tree.get_root());
	}
    
    persistent_binary_tree_array merge(const persistent_binary_tree_array& r) const {
        return persistent_binary_tree_array(tree_type::merge(node_type::duplicate_node(root), node_type::duplicate_node(r.root)));
    }
    
    std::pair<persistent_binary_tree_array, persistent_binary_tree_array> split(int64_t k) const {
        assert(0 <= k && k <= node_type::size(root));
        auto [nl, nr] = tree_type::split(node_type::duplicate_node(root), k);
        return std::make_pair(
            persistent_binary_tree_array(nl),
            persistent_binary_tree_array(nr)
        );
    }
    
    key_type prod(int64_t l, int64_t r) const requires foldable_binary_tree_concept<tree_type> {
        tree.set_root(node_type::duplicate_node(root));
		return tree.prod(l, r);
    }
    
    persistent_binary_tree_array duplicate() const {
		return persistent_binary_tree_array(node_type::duplicate_node(root));
	}
};

} // namespace stk
