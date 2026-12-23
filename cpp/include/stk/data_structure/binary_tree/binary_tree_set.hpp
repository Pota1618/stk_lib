#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "internal/storage.hpp"

#include <type_traits>
#include <set>

namespace stk {

template <binary_tree_concept Tree, bool AllowMulti = false>
class basic_binary_tree_set {
public:
	// unique allocator でなければパスコピーが行われる
    static constexpr bool is_persistent = !std::same_as<
		typename Tree::allocator_type,
		internal::unique_allocator<typename Tree::node_type>>;
    static constexpr bool is_foldable = foldable_binary_tree_concept<Tree>;
    
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using key_type = node_type::key_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using iterator_type = const_binary_tree_iterator<basic_binary_tree_set>;
    
private:
    friend class internal::binary_tree_root_access;
    node_ptr_type root;
    inline static constexpr auto& pool = tree_type::pool;
    inline static constexpr node_ptr_type nil = 0;
    
public:
    basic_binary_tree_set() : root(nil) {}
    
    basic_binary_tree_set(const basic_binary_tree_set& other) requires (is_persistent) 
        : root(pool.retain(other.root)) {}
        
    basic_binary_tree_set(basic_binary_tree_set&& other) noexcept
        : root(std::exchange(other.root, nil)) {}
    
public:
    explicit basic_binary_tree_set(const std::set<key_type>& st) : root(nil) {
        // TODO : implement O(N) build method
        int64_t i = 0;
        for(const auto& x : st) {
            root = tree_type::insert(root, i, pool.allocate(node_type(x)));
            ++i;
        }
    }
    
    explicit basic_binary_tree_set(const std::multiset<key_type>& st) : root(nil) {
        // TODO : implement O(N) build method
        int64_t i = 0;
        for(const auto& x : st) {
            root = tree_type::insert(root, i, pool.allocate(node_type(x)));
            ++i;
        }
    }
    
private:
    explicit basic_binary_tree_set(node_ptr_type new_root) requires (is_persistent) : root(new_root) {}

public:    
    ~basic_binary_tree_set() { pool.free(root); }

public:
    basic_binary_tree_set& operator=(basic_binary_tree_set other) {
        swap(other);
        return *this;
    }
    
    void swap(basic_binary_tree_set& other) noexcept {
        std::swap(root, other.root);
    }
    
    std::int64_t size() const { return pool[root].size(); }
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
    
    std::pair<basic_binary_tree_set, bool>
    insert(const key_type& key) const requires (!AllowMulti && is_persistent) {
        iterator_type it = lower_bound(key);
        auto [new_root, inserted] = insert_impl(it, key);
        return std::make_pair(basic_binary_tree_set(new_root), inserted);
    }
    
    std::pair<iterator_type, bool>
    insert(const key_type& key) requires (!AllowMulti && !is_persistent) {
        iterator_type it = lower_bound(key);
        auto [new_root, inserted] = insert_impl(it, key);
        root = new_root;
        return std::make_pair(it, inserted);
    }
    
    // multiset insert
    basic_binary_tree_set
    insert(const key_type& key) const requires (AllowMulti && is_persistent) {
        iterator_type res = upper_bound(key);
        node_ptr_type ptr = pool.allocate(node_type(key));
        return basic_binary_tree_set(tree_type::insert(pool.retain(root), res.get_idx(), ptr));
    }
    
    // multiset insert
    iterator_type
    insert(const key_type& key) requires (AllowMulti && !is_persistent) {
        iterator_type res = upper_bound(key);
        node_ptr_type ptr = pool.allocate(node_type(key));
        root = tree_type::insert(pool.retain(root), res.get_idx(), ptr);
        return res;
    }
    
    std::pair<basic_binary_tree_set, std::int64_t>
    erase(const key_type& key) const requires (is_persistent) {
        auto it_l = lower_bound_impl(root, key);
        auto it_r = upper_bound_impl(root, key);
        return erase_index(it_l, it_r);
    }
    
    // key を削除
    std::int64_t
    erase(const key_type& key) requires (!is_persistent) {
        auto it_l = lower_bound_impl(root, key);
        auto it_r = upper_bound_impl(root, key);
        return erase_index(it_l, it_r);
    }
    
    // lx <= key < rx を削除
    std::pair<basic_binary_tree_set, std::int64_t>
    erase(const key_type& lx, const key_type& rx) const requires (is_persistent) {
        auto it_l = lower_bound_impl(root, lx);
        auto it_r = lower_bound_impl(root, rx);
        return erase_index(it_l, it_r);
    }
    
    // lx <= key < rx を削除
    std::int64_t
    erase(const key_type& lx, const key_type& rx) requires (!is_persistent) {
        auto it_l = lower_bound_impl(root, lx);
        auto it_r = lower_bound_impl(root, rx);
        return erase_index(it_l, it_r);
    }
    
    // [l, r) 番目までの要素を削除
    std::pair<basic_binary_tree_set, std::int64_t>
    erase_index(std::int64_t l, std::int64_t r) const requires (is_persistent) {
        auto [new_root, cnt] = erase_index_impl(l, r);
        return std::make_pair(basic_binary_tree_set(new_root), cnt);
    }
    
    // [l, r) 番目までの要素を削除
    std::int64_t
    erase_index(std::int64_t l, std::int64_t r) requires (!is_persistent) {
        auto [new_root, cnt] = erase_index_impl(l, r);
        root = new_root;
        return cnt;
    }
    
    // idx 番目の要素
    const key_type& get(std::int64_t idx) const {
        assert(0 <= idx && idx < size());
        
        auto t = root;
        while(t != nil) {
            const auto l = pool[t].left;
            const auto s = pool[l].size();

            if(idx < s) t = l;
            else if(idx == s) return pool[t].key;
            else {
                idx -= s + 1;
                t = pool[t].right;
            }
        }
        assert(false);        
    }
    
    // lx <= key < rx である key の個数
    std::int64_t count(const key_type& lx, const key_type& rx) const {
        int64_t l = lower_bound_impl(root, lx);
        int64_t r = lower_bound_impl(root, rx);
        return std::max(r - l, std::int64_t(0));
    }
    
    // lx <= key < rx である key の積
    key_type prod(const key_type& lx, const key_type& rx) const
    requires (is_foldable && is_persistent) {
        // internal::allocator_rollback rollback(pool);
        
        int64_t l = lower_bound_impl(root, lx);
        int64_t r = lower_bound_impl(root, rx);
        return prod_index(l, r);
    }
    
    // lx <= key < rx である key の積
    key_type prod(const key_type& lx, const key_type& rx) 
    requires (is_foldable && !is_persistent) {
        int64_t l = lower_bound_impl(root, lx);
        int64_t r = lower_bound_impl(root, rx);
        return prod_index(l, r);
    }
    
    // [l, r) 番目の要素の積
    key_type prod_index(std::int64_t l, std::int64_t r) const 
    requires (is_foldable && is_persistent)  {
        // internal::allocator_rollback rollback(pool);
        return prod_index_impl(l, r).second;
    }
    
    // [l, r) 番目の要素の積
    key_type prod_index(std::int64_t l, std::int64_t r) 
    requires (is_foldable && !is_persistent)  {
        auto [new_root, res] = prod_index_impl(l, r);
        root = new_root;
        return res;
    }

private:
    int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == nil) return nil;
		
		if(pool[tree].key < key) 
			return pool[pool[tree].left].size() + lower_bound_impl(pool[tree].right, key) + 1;
		else
			return lower_bound_impl(pool[tree].left, key);
	}

    int64_t upper_bound_impl(node_ptr_type tree, const key_type& key) const {
        if(tree == nil) return nil;
        
        // tree->key <= key と同値
        if(!(key < pool[tree].key))
            return pool[pool[tree].left].size() + upper_bound_impl(pool[tree].right, key) + 1;
        else 
            return upper_bound_impl(pool[tree].left, key);
    }
    
private:
    std::pair<node_ptr_type, std::int64_t> erase_index_impl(std::int64_t l, std::int64_t r) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        if(l >= r) {
            return std::make_pair(pool.retain(root), (std::int64_t)0);
        }
        
        node_ptr_type nl, nm, nr;
        std::tie(nm, nr) = tree_type::split(pool.retain(root), r);
        std::tie(nl, nm) = tree_type::split(nm, l);

        pool.free(nm);
        
        return std::make_pair(tree_type::merge(nl, nr), r - l);
    }
    
    std::pair<node_ptr_type, bool> insert_impl(const iterator_type it, const key_type& key) const
    requires (!AllowMulti) {
        if(it != end() && !(*it < key || key < *it)) {
            return std::make_pair(pool.retain(root), false);
        }
        
        node_ptr_type ptr = pool.allocate(node_type(key));
        auto new_root = tree_type::insert(pool.retain(root), it.get_idx(), ptr);
        
        return std::make_pair(new_root, true);
    }
    
    inline std::pair<node_ptr_type, key_type> prod_index_impl(std::int64_t l, std::int64_t r) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        if(l >= r) {
            return std::make_pair(root, node_type::key_monoid::e());
        }

        node_ptr_type nl, nm, nr;
        std::tie(nl, nm) = tree_type::split(pool.retain(root), l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		
        if constexpr (is_persistent) {
            auto res = pool[nm].prod;
            
            pool.free(nl);
            pool.free(nm);
            pool.free(nr);
            
            return std::make_pair(nil, std::move(res));
        }
        else {
            const auto prod = pool[nm].prod;
            auto new_root = tree_type::merge(tree_type::merge(nl, nm), nr);
            return std::make_pair(new_root, prod);
        }
    }
};
    
template <binary_tree_concept Tree>
using binary_tree_multiset = basic_binary_tree_set<Tree, true>;

} // namespace stk


#include "internal/default_binary_tree.hpp"
#include <type_traits>

namespace stk {

template <class T, bool Persistent = false>
using ordered_set = basic_binary_tree_set<
    std::conditional_t<Persistent,
        internal::default_persistent_tree<T>,
        internal::default_tree<T>
    >, false>;
    
template <class T, bool Persistent = false>
using ordered_multiset = basic_binary_tree_set<
    std::conditional_t<Persistent,
        internal::default_persistent_tree<T>,
        internal::default_tree<T>
    >, true>;
    
template <class M, bool Persistent = false>
using foldable_ordered_set = basic_binary_tree_set<
    std::conditional_t<Persistent,
        internal::default_persistent_foldable_tree<M>,
        internal::default_foldable_tree<M>
    >, false>;
    
template <monoid_concept M, bool Persistent = false>
using foldable_ordered_multiset = basic_binary_tree_set<
    std::conditional_t<Persistent,
        internal::default_persistent_foldable_tree<M>,
        internal::default_foldable_tree<M>
    >, true>;

} // namespace stk
