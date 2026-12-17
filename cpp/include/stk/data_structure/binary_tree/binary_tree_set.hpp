#pragma once

#include <cassert>
#include <memory>
#include <set>

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"

namespace stk {
	
template <binary_tree_concept Tree, bool AllowMulti = false>
class binary_tree_set {
public:
	using tree_type = Tree;
	using node_type = Tree::node_type;
	using key_type = node_type::key_type;
	using node_ptr_type = Tree::node_ptr_type;
	using iterator_type = const_binary_tree_iterator<binary_tree_set>;
	
private:
	// アクセス用クラスを friend にすることで、アクセス用クラスを継承して root を触れるようになる
	friend class internal::binary_tree_root_access;
	node_ptr_type root;
	
public:
	binary_tree_set() : root(nullptr) {}
	binary_tree_set(const std::set<key_type>& st) {
		for(const auto& x : st) {
			root = tree_type::merge(root, std::make_shared<node_type>(x));
		}
	}
	binary_tree_set(const std::multiset<key_type>& st) {
		for(const auto& x : st) {
			root = tree_type::merge(root, std::make_shared<node_type>(x));
		}
	}
	
	int64_t size() const { return node_type::size(root); }
	iterator_type begin() const { return iterator_type(0, this); }
	iterator_type end() const { return iterator_type(size(), this); }
	
	std::pair<iterator_type, bool> insert(const key_type& key) 
	requires (!AllowMulti) {
		iterator_type res = lower_bound(key);
		if(res == end() || *res != key) {
			root = tree_type::insert(root, res.get_idx(), std::make_shared<node_type>(key));
			return std::make_pair(res, true);
		}
		return std::make_pair(res, false);
	}
	
	iterator_type insert(const key_type& key) 
	requires (AllowMulti) {
		iterator_type res = upper_bound(key);
		root = tree_type::insert(root, res.get_idx(), std::make_shared<node_type>(key));
		return res;
	}
	
	// 削除した個数を返す
	std::int64_t erase(const key_type& key) {
		iterator_type it_l = lower_bound(key);
        iterator_type it_r = upper_bound(key);
        return erase_index(it_l.get_idx(), it_r.get_idx());
	}
	
	std::int64_t erase(const iterator_type& it) {
		if(it == end()) return 0;
        return erase_index(it.get_idx());
    }
    
	// lx <= x < lr を削除
    std::int64_t erase(const key_type& lx, const key_type& rx) {
		// lx >= rx と同値
        if(!(lx < rx)) return 0;
        iterator_type it_l = lower_bound(lx);
        iterator_type it_r = lower_bound(rx);
        return erase_index(it_l.get_idx(), it_r.get_idx());
    }
	
	// idx 番目を削除
	std::int64_t erase_index(std::int64_t idx) {
        assert(0 <= idx && idx < size());
        return erase_index(idx, idx + 1);
    }
	
	// [l, r) を削除
	std::int64_t erase_index(std::int64_t l, std::int64_t r) {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        if(l >= r) return 0;
        
        node_ptr_type nl, nm, nr;
        std::tie(nm, nr) = tree_type::split(root, r);
        std::tie(nl, nm) = tree_type::split(nm, l);
        root = tree_type::merge(nl, nr);
        return r - l;
    }
	
	key_type get(int64_t k) {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
	
	const key_type& get(int64_t k) const {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
	
	iterator_type lower_bound(const key_type& key) const {
		int64_t idx = lower_bound_impl(this->root, key);
		return idx == node_type::size(this->root) ? end() : iterator_type(idx, this);
	}
	
	iterator_type upper_bound(const key_type& key) const {
		int64_t idx = upper_bound_impl(this->root, key);
		return idx == node_type::size(this->root) ? end() : iterator_type(idx, this);
	}
	
	std::int64_t count(const key_type& x) const {
        iterator_type it_l = lower_bound(x);
        iterator_type it_r = upper_bound(x);
        return it_r.get_idx() - it_l.get_idx();
    }
	
	std::int64_t count(const key_type& lx, const key_type& rx) const {
        iterator_type it_l = lower_bound(lx);
        iterator_type it_r = lower_bound(rx);
        return it_r.get_idx() - it_l.get_idx();
    }
	
	iterator_type find(const key_type& x) {
		auto it = lower_bound(x);
		const key_type& val = *it;
		// val != x と同値
		if(it == end() || ((val < x) || (x < val))) return end();
		else return it;
	}
	
	// key をモノイドとしたときの l 以上 r 以下の要素すべての積
	key_type prod(const key_type& lx, const key_type& rx) 
	requires foldable_binary_tree_concept<tree_type> {
		int64_t l = lower_bound_impl(root, lx);
		int64_t r = lower_bound_impl(root, rx);
        
		if(l >= r) return node_type::key_monoid::e();
		
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(root, l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		auto res = nm->prod;
		root = tree_type::merge(tree_type::merge(nl, nm), nr);
		return res;
    }
	
private:
	int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == nullptr) return 0;
		
		if(tree->key < key) 
			return node_type::size(tree->left) + lower_bound_impl(tree->right, key) + 1;
		else
			return lower_bound_impl(tree->left, key);
	}
	
	int64_t upper_bound_impl(node_ptr_type tree, const key_type& key) const {
        if(tree == nullptr) return 0;
        
        // tree->key <= key と同値
        if(!(key < tree->key))
            return node_type::size(tree->left) + upper_bound_impl(tree->right, key) + 1;
        else 
            return upper_bound_impl(tree->left, key);
    }
};

template <binary_tree_concept Tree>
using binary_tree_multiset = binary_tree_set<Tree, true>;

} // namespace stk
