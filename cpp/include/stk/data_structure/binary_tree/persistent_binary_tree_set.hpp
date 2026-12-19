#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "binary_tree_set.hpp"

namespace stk {

template <binary_tree_concept Tree, bool AllowMulti = false>
class persistent_binary_tree_set {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using key_type = node_type::key_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using iterator_type = const_binary_tree_iterator<persistent_binary_tree_set>;
private:
    node_ptr_type root;
    static constexpr auto& pool = node_type::pool_;
public:
    persistent_binary_tree_set() : root(0) {}
    explicit persistent_binary_tree_set(const persistent_binary_tree_set& other) : root(other.root) {}
    explicit persistent_binary_tree_set(node_ptr_type new_root) : root(new_root) {}
    explicit persistent_binary_tree_set(const std::set<key_type>& st) {
        // TODO : implement build method
        int64_t i = 0;
        for(const auto& x : st) {
            root = tree_type::insert(root, i, pool.insert(node_type(x)));
            ++i;
        }
    }
    
    int64_t size() const { return pool[root].size(); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
    
    iterator_type lower_bound(const key_type& key) const {
		int64_t idx = lower_bound_impl(root, key);
		return idx == size() ? end() : iterator_type(idx, this);
	}

    iterator_type upper_bound(const key_type& key) const {
		int64_t idx = upper_bound_impl(root, key);
		return idx == size() ? end() : iterator_type(idx, this);
	}
    
    persistent_binary_tree_set insert(const key_type& key) const
    requires (!AllowMulti) {
        iterator_type res = lower_bound(key);
        const auto& val = *res;
        if(!(val < key || key < val)) {
            return persistent_binary_tree_set(root);
        }
        
        node_ptr_type ptr = node_type::pool_.insert(node_type(key));
        auto new_root = tree_type::insert(tree_type::duplicate_node(root), res.get_idx(), ptr);
        return persistent_binary_tree_set(new_root);
    }
    
    // multiset insert
    persistent_binary_tree_set insert(const key_type& key) const
    requires (AllowMulti) {
        iterator_type res = upper_bound(key);
        node_ptr_type ptr = node_type::pool_.insert(node_type(key));
        auto new_root = tree_type::insert(tree_type::duplicate_node(root), res.get_idx(), ptr);
        return persistent_binary_tree_set(new_root);
    }
    
    persistent_binary_tree_set erase(const key_type& key) const {
        iterator_type it_l = lower_bound(key);
        iterator_type it_r = upper_bound(key);
        return erase_index(it_l.get_idx(), it_r.get_idx());
    }
    
    persistent_binary_tree_set erase_index(std::int64_t l, std::int64_t r) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        if(l >= r) return persistent_binary_tree_set(root);
        
        node_ptr_type nl, nm, nr;
        std::tie(nm, nr) = tree_type::split(tree_type::duplicate_node(root), r);
        std::tie(nl, nm) = tree_type::split(nm, l);
        auto new_root = tree_type::merge(nl, nr);
        return persistent_binary_tree_set(new_root);
    }
    
    const key_type& get(std::int64_t idx) const {
        return pool[tree_type::get(root, idx)].key;
    }
    
    // key をモノイドとしたときの l 以上 r 以下の要素すべての積
    key_type prod(const key_type& lx, const key_type& rx) const {
        int64_t l = lower_bound_impl(root, lx);
        int64_t r = lower_bound_impl(root, rx);
        
        return prod_index(l, r);
    }
    
    key_type prod_index(std::int64_t l, std::int64_t r) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        typename node_type::allocator_type::rollback rollback(node_type::pool_);
        if(l >= r) return node_type::key_monoid::e();

        node_ptr_type nl, nm, nr;
        std::tie(nl, nm) = tree_type::split(tree_type::duplicate_node(root), l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		auto res = pool[nm].prod;

        return res;
    }

private:
    int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == 0) return 0;
		
		if(pool[tree].key < key) 
			return pool[pool[tree].left].size() + lower_bound_impl(pool[tree].right, key) + 1;
		else
			return lower_bound_impl(pool[tree].left, key);
	}

    int64_t upper_bound_impl(node_ptr_type tree, const key_type& key) const {
        if(tree == 0) return 0;
        
        // tree->key <= key と同値
        if(!(key < pool[tree].key))
            return pool[pool[tree].left].size() + upper_bound_impl(pool[tree].right, key) + 1;
        else 
            return upper_bound_impl(pool[tree].left, key);
    }
};
    
template <binary_tree_concept Tree>
using persistent_binary_tree_multiset = persistent_binary_tree_set<Tree, true>;

} // namespace stk
