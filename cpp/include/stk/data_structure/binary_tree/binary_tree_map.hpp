#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "internal/storage.hpp"

#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <map>

namespace stk {

template <binary_tree_concept Tree>
class basic_binary_tree_map {
public:
	// unique allocator でなければパスコピーが行われる
    static constexpr bool is_persistent = !std::same_as<
		typename Tree::allocator_type,
		internal::unique_allocator<typename Tree::node_type>>;
	inline static constexpr bool is_foldable = foldable_binary_tree_concept<Tree>;
    inline static constexpr bool is_lazy = lazy_binary_tree_concept<Tree>;
	static_assert(!reversible_binary_tree_concept<Tree>);

public:
	using tree_type = Tree;
	using node_type = tree_type::node_type;
	using node_ptr_type = tree_type::node_ptr_type;
	using pair_type = node_type::key_type;
	using const_key_type = pair_type::first_type;
	using key_type = std::remove_const_t<const_key_type>;
	using value_type = pair_type::second_type;
	using iterator_type = std::conditional_t<is_persistent || is_foldable || is_lazy,
		const_binary_tree_iterator<basic_binary_tree_map>,
		binary_tree_iterator<basic_binary_tree_map>>;
	
private:
	friend class internal::binary_tree_root_access;
	node_ptr_type root;
	inline static constexpr auto& pool = tree_type::pool;
	inline static constexpr node_ptr_type nil = 0;
public:
	basic_binary_tree_map() : root(nil) {}
	
	basic_binary_tree_map(const basic_binary_tree_map& other) requires (is_persistent) 
        : root(pool.retain(other.root)) {}
        
    basic_binary_tree_map(basic_binary_tree_map&& other) noexcept
        : root(std::exchange(other.root, nil)) {}
	
	basic_binary_tree_map(const std::map<key_type, value_type>& mp) {
		std::vector<pair_type> vec;
		vec.reserve(mp.size());
		for(const auto& p : mp) {
			vec.emplace_back(p);
		}
		root = build(vec, 0, (std::int64_t)vec.size());
	}
	
	~basic_binary_tree_map() { pool.free(root); }
	
private:
	basic_binary_tree_map(node_ptr_type new_root)
	requires (is_persistent) : root(new_root) {}
	
public:
	basic_binary_tree_map& operator=(basic_binary_tree_map other) {
        swap(other);
        return *this;
    }
    
    void swap(basic_binary_tree_map& other) noexcept {
        std::swap(root, other.root);
    }
	
	std::int64_t size() const { return pool[root].size(); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
	
	pair_type& get(std::int64_t idx) const requires (!is_persistent && !is_foldable) {
        assert(0 <= idx && idx < size());
        return pool[get_impl(idx)].key;     
    }
	
	pair_type get(std::int64_t idx) const requires (is_persistent || is_foldable) {
        assert(0 <= idx && idx < size());
		if constexpr (!is_lazy)
        	return pool[get_impl(idx)].key;
		else
			return get_lazy_impl(root, idx);
    }
	
	value_type& at(const key_type& key) requires (!is_persistent && !is_foldable) {
		iterator_type it = lower_bound(key);
		if (it == end() || (*it).first != key) {
			throw std::out_of_range("stk::map::at: key not found");
        }
		return (*it).second;
	}
	
	value_type at(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if (it == end() || (*it).first != key) {
            throw std::out_of_range("stk::map::at: key not found");
        }
		return (*it).second;
	}
	
	// 存在しなければ新しくデフォルト値で初期化
	value_type& operator[](const key_type& key)
	requires (!is_persistent && !is_foldable) {
		auto [it, b] = insert(std::make_pair(key, value_type{}));
		return (*it).second;
	}
	
	// 存在しない場合はあらたな要素を構築する
	// operator[] の代わり
	basic_binary_tree_map set(const key_type& key, const value_type& val) const
	requires (is_persistent) {
		auto new_root = set_impl(key, val);
		return basic_binary_tree_map(new_root);
	}
	
	void set(const key_type& key, const value_type& val)
	requires (!is_persistent) {
		root = set_impl(key, val);
	}
	
	iterator_type lower_bound(const key_type& key) const {
		std::int64_t idx = lower_bound_impl(root, key);
		return idx == size() ? end() : iterator_type(idx, this);
	}
	
	iterator_type upper_bound(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if(it == end() || (*it).first != key) return it;
		else { ++it; return it; }
	}
	
	// 存在していたら上書きしないでそのイテレータを返す
	std::pair<iterator_type, bool> insert(const pair_type& p)
	requires (!is_persistent) {
		std::int64_t k = lower_bound_impl(root, p.first);
		if(can_insert_impl(k, p.first)) {
			root = tree_type::insert(pool.retain(root), k, pool.allocate(node_type(p)));
			return std::make_pair(iterator_type(k, this), true);
		}
		else {
			return std::make_pair(iterator_type(k, this), false);
		}
	}
	
	std::pair<basic_binary_tree_map, bool> insert(const pair_type& p) const
	requires (is_persistent) {
		std::int64_t k = lower_bound_impl(root, p.first);
		if(can_insert_impl(k, p.first)) {
			auto new_root = tree_type::insert(pool.retain(root), k, pool.allocate(node_type(p)));
			return std::make_pair(basic_binary_tree_map(new_root), true);
		}
		else {
			return std::make_pair(basic_binary_tree_map(pool.retain(root)), false);
		}
	}
	
	// 削除した個数を返す
	std::int64_t erase(const key_type& key)
	requires (!is_persistent) {
		auto [new_root, cnt] = erase_impl(key);
		root = new_root;
		return cnt;
	}
	
	std::pair<basic_binary_tree_map, std::int64_t> erase(const key_type& key) const
	requires (is_persistent) {
		auto [new_root, cnt] = erase_impl(key);
		return std::make_pair(basic_binary_tree_map(new_root), cnt);
	}
	
	int64_t count(const key_type& key) const {
		auto it_l = lower_bound_impl(root, key);
		auto it_r = upper_bound_impl(root, key);
		return it_r - it_l;
	}
	
    template <class Node = node_type>
    requires (is_lazy && is_persistent)
    basic_binary_tree_map apply(const key_type& lx, const key_type& rx, const Node::lazy_type& f) const {
        auto l = lower_bound_impl(root, lx);
		auto r = lower_bound_impl(root, rx);
		auto new_root = apply_impl(l, r, f);
        return basic_binary_tree_map(new_root);
    }
    
    template <class Node = node_type>
    requires (is_lazy && !is_persistent)
    void apply(const key_type& lx, const key_type& rx, const Node::map_monoid::second_type::lazy_monoid::value_type& f) {
		auto l = lower_bound_impl(root, lx);
		auto r = lower_bound_impl(root, rx);
        root = apply_impl(l, r, f);
	}
	
	value_type prod(const key_type& lx, const key_type& rx) const 
    requires (is_foldable && is_persistent)  {
		auto l = lower_bound_impl(root, lx);
		auto r = lower_bound_impl(root, rx);
        return prod_impl(l, r).second;
    }
	
	value_type prod(const key_type& lx, const key_type& rx) 
    requires (is_foldable && !is_persistent) {
		auto l = lower_bound_impl(root, lx);
		auto r = lower_bound_impl(root, rx);
        auto [new_root, res] = prod_impl(l, r);
        root = new_root;
        return res;
    }
	
private:
	node_ptr_type build(const std::vector<pair_type>& vec, int64_t l, int64_t r) {
        if(l >= r) return nil;
        int64_t mid = l + (r - l) / 2;
        node_ptr_type new_root = pool.allocate(node_type(vec[mid]));
        pool[new_root].left = build(vec, l, mid);
        pool[new_root].right = build(vec, mid + 1, r);
        tree_type::update(new_root);
        return new_root;
    }
	
	static inline bool equal(const key_type& lhs, const key_type& rhs) {
		return !(lhs < rhs || rhs < lhs);
	}
	
	node_ptr_type get_impl(std::int64_t idx) const {
		auto t = root;
        while(t != nil) {
            const auto l = pool[t].left;
            const auto s = pool[l].size();

            if(idx < s) t = l;
            else if(idx == s) return t;
            else {
                idx -= s + 1;
                t = pool[t].right;
            }
        }
        assert(false);
	}
	
	static pair_type get_lazy_impl(node_ptr_type t, std::int64_t k)
    requires (is_lazy) {
        using MM = typename node_type::map_monoid;
        using LM = typename node_type::lazy_monoid;

        assert(0 <= k && k < pool[t].size());

        auto f = LM::e();

        while (true) {
            auto& nd = pool[t];

            auto l = nd.left;
            auto r = nd.right;

            const auto sz = pool[l].size();

            if (sz == k) {
                return MM::mapping(f, nd.key);
            }

            // 子ノードに伝播すべき情報の累積
            if (nd.has_lazy()) {
                f = LM::op(f, nd.lazy);
            }

            if (k < sz) {
                t = l;
            } else {
                k -= sz + 1;
                t = r;
            }
        }
    }
	
	node_ptr_type set_impl(const key_type& key, const value_type& val) const {
		auto k = lower_bound_impl(root, key);
		if(k == size()) {
			return tree_type::insert(pool.retain(root), k, pool.allocate(node_type(std::make_pair(key, val))));
		}
		
		auto ptr = get_impl(k);
		
		const auto& existing_key = pool[ptr].key.first;
		auto new_root = pool.retain(root);
		if(equal(existing_key, key)) { // end() || key != existing_key
			new_root = tree_type::erase(new_root, k);
		}
		new_root = tree_type::insert(new_root, k, pool.allocate(node_type(std::make_pair(key, val))));
		
		return new_root;
	}
	
	// insert できる場合は index, できなかった場合は -1 を返す
	inline bool can_insert_impl(std::int64_t k, const key_type& key) const {
		// it == end()
		bool do_insert = k == size();
		if(!do_insert) {
			const auto existing_key = get(k).first;
			// existing_key != target_key
			if(!equal(existing_key, key)) {
				do_insert = true;
			}
		}
		
		// it == end() || exsisting_key != target_key
		return do_insert;
	}
	
	std::pair<node_ptr_type, std::int64_t> erase_impl(const key_type& key) const {
		auto k = lower_bound_impl(root, key);
		if(k == size()) {
			return std::make_pair(pool.retain(root), (std::int64_t)0);
		}
		
		auto existing_key = get(k).first;
		if(equal(existing_key, key)) {
			auto new_root = tree_type::erase(pool.retain(root), k);
			return std::make_pair(new_root, (std::int64_t)1);
		}
		else {
			return std::make_pair(pool.retain(root), (std::int64_t)0);
		}
	}

	int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == nil) return nil;
		
		// キーのみを比較する
		if(pool[tree].key.first < key) 
			return pool[pool[tree].left].size() + lower_bound_impl(pool[tree].right, key) + 1;
		else
			return lower_bound_impl(pool[tree].left, key);
	}
	
	int64_t upper_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == nil) return nil;
		
		// キーのみを比較する
		// tree.first <= key と同じ意味
		if(!(key < pool[tree].key.first)) 
			return pool[pool[tree].left].size() + upper_bound_impl(pool[tree].right, key) + 1;
		else
			return upper_bound_impl(pool[tree].left, key);
	}
	
	inline std::pair<node_ptr_type, value_type> prod_impl(std::int64_t l, std::int64_t r) const 
    requires (is_foldable) {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        if(l >= r) {
            return std::make_pair(root, node_type::key_monoid::e().second);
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
            return std::make_pair(new_root, prod.second);
        }
    }
	
	template <class Node = node_type>
    requires (is_lazy)
    inline node_ptr_type apply_impl(std::int64_t l, std::int64_t r, const Node::map_monoid::second_type::lazy_monoid::value_type& f) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());

        if (l >= r) return pool.retain(root);

        using MM = typename Node::map_monoid;

        auto dfs = [&](auto&& dfs, node_ptr_type x, std::int64_t l, std::int64_t r) -> node_ptr_type {
			auto ff = std::make_pair(Node::map_monoid::first_type::lazy_monoid::e(), f);
			
            // 完全被覆
            if (l == 0 && r == pool[x].size()) {
                x = pool.writable(x);
				pool[x].map(ff);
                return x;
            }
            
            // 遅延伝播・子ノードの永続化
            x = tree_type::prepare(x);
            
            const auto nl = pool[x].left;
            const auto nr = pool[x].right;
            const std::int64_t k = pool[nl].size();

            // 左部分木
            if (l < k) {
                pool[x].left = dfs(dfs, nl, l, std::min(r, k));
            }

            // 自身の要素
            if (l <= k && k < r) {
                pool[x].key = MM::mapping(ff, pool[x].key);
            }

            // 右部分木
            if (k + 1 < r) {
                pool[x].right = dfs(dfs, nr, std::max<std::int64_t>(0, l-k-1), r-k-1);
            }

            // 区間積などの再計算
            tree_type::update(x);
            return x;
        };

        return dfs(dfs, pool.retain(root), l, r);
    }
};

} // namespace stk

#include "internal/default_binary_tree.hpp"
#include "stk/math/algebraic_structures.hpp"
#include <type_traits>

namespace stk {

template <class Key, class Value, bool Persistent = false>
using ordered_map = basic_binary_tree_map<
	std::conditional_t<Persistent,
		internal::default_persistent_tree<std::pair<const Key, Value>>,
		internal::default_tree<std::pair<const Key, Value>>
	>>;

template <monoid_concept KeyMonoid, monoid_concept ValueMonoid, bool Persistent = false>
using foldable_ordered_map = basic_binary_tree_map<
	std::conditional_t<Persistent,
		internal::default_persistent_foldable_tree<
			product_monoid<KeyMonoid, ValueMonoid>
		>,
		internal::default_foldable_tree<
			product_monoid<KeyMonoid, ValueMonoid>
		>
	>>;

template <map_monoid_concept KeyMapMonoid, map_monoid_concept ValueMapMonoid, bool Persistent = false>
using lazy_ordered_map = basic_binary_tree_map<
	std::conditional_t<Persistent,
		internal::default_persistent_lazy_tree<
			product_map_monoid<KeyMapMonoid, ValueMapMonoid>
		>,
		internal::default_lazy_tree<
			product_map_monoid<KeyMapMonoid, ValueMapMonoid>
		>
	>>;
	
}

