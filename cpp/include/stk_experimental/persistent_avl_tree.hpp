#pragma once

#include <cstdint>
#include <vector>
#include <set>

#include "stk/data_structure/binary_tree/internal/binary_tree_iterator.hpp"

namespace stk::experimental {

template <typename M>
struct persistent_avl_tree_node {
    using key_monoid = M;
	using key_type = M::value_type;
    using node_type = persistent_avl_tree_node;
    using node_ptr_type = std::int64_t;
    key_type key;
    key_type prod;
    node_ptr_type left, right;
    std::int64_t subtree_info; // [size][height] = [56 bit][6 bit]
    
    inline static std::vector<node_type> pool = std::vector<node_type>(1);

    constexpr persistent_avl_tree_node()
        : key(M::e()), prod(M::e()), left(0), right(0), subtree_info(0) {}
    constexpr persistent_avl_tree_node(const key_type& x)
        : key(x), prod(x), left(0), right(0), subtree_info(0b1000001) {}
    
    inline std::int64_t size() { return subtree_info >> 6; }
    inline std::int8_t height() { return subtree_info & 0b111111; }
    
    inline std::int8_t balance_factor() { return pool[left].height() - pool[right].height(); }
    
    inline void update() {
        subtree_info = ((pool[left].size() + 1 + pool[right].size()) << 6) | (1 + std::max(pool[left].height(), pool[right].height()));
        prod = key_monoid::op(
				(pool[right].prod), key_monoid::op(
				key,
				(pool[left].prod)
			)
		);
    }

    static node_ptr_type make_node(const key_type& x) {
        node_ptr_type res = node_ptr_type(pool.size());
        pool.emplace_back(node_type(x));
        return res;
    }

    // for the concepts
    inline static std::int64_t size(node_ptr_type node) { return 0; }
};

template <class Node>
class basic_persistent_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = std::int64_t;
    using key_type = node_type::key_type;
    static constexpr bool enable_path_copying = true;
public:
    static node_ptr_type join(node_ptr_type tl, node_ptr_type node, node_ptr_type tr) {
        std::int8_t bf = get_height(tl) - get_height(tr);
		if (-1 <= bf && bf <= 1) {
            get_left(node) = tl;
            get_right(node) = tr;
            update(node);
            return node;
		}
        else if (bf > 0) {
            get_right(tl) = join(duplicate_node(get_right(tl)), node, tr);
            return balance(tl);
		}
        else {
            get_left(tr) = join(tl, node, duplicate_node(get_left(tr)));
            return balance(tr);
		}
    }

    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == 0) return {0, 0};
        
        // 子を独立させる
        node_ptr_type l = duplicate_node(get_left(node));
        node_ptr_type r = duplicate_node(get_right(node));
    
        // ルートにひとつに独立させる
        get_left(node) = 0;
        get_right(node) = 0;
        
		auto lsize = get_size(l);
		if (index < lsize) {
			auto [tl, tr] = split(l, index);
			return {tl, join(tr, node, r)};
		}
        else if (index > lsize) {
			auto [tl, tr] = split(r, index - lsize - 1);
			return {join(l, node, tl), tr};
		} 
        else {
            return {l, join(0, node, r)};
        }
	}

    static node_ptr_type merge(node_ptr_type tl, node_ptr_type tr) {
        if(tl == 0) return tr;
        if(tr == 0) return tl;
        auto [tl2, mid] = split_last(tl);
        return join(tl2, mid, tr);
    }

    static node_ptr_type insert(node_ptr_type t, std::int64_t k, node_ptr_type node) {
		auto [l, r] = split(t, k);
		return join(l, node, r);
	}

    static node_ptr_type erase(node_ptr_type t, int64_t k) {
		auto right = split(t, k + 1); // [k][1],[n-k-1]
		auto left = split_last(right.first); // [k],[1]
		return merge(left.first, right.second); // [k][n-k-1]
	}

    static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == 0) return t;
		int64_t sz = get_size(get_left(t));
		
		if(sz > k) return get(get_left(t), k);
		else if(sz < k) return get(get_right(t), k - sz - 1);
		else return t;
	}

    inline static node_ptr_type duplicate_node(node_ptr_type node) {
        if(node == 0) return 0;
        
        node_ptr_type new_node = node_ptr_type(node_type::pool.size());
        node_type::pool.emplace_back(node_type::pool[node]);
        return new_node;
	}

public:
    inline static node_ptr_type& get_left(node_ptr_type node) { return node_type::pool[node].left; }
    inline static node_ptr_type& get_right(node_ptr_type node) { return node_type::pool[node].right; }
    inline static auto get_size(node_ptr_type node) { return node_type::pool[node].size(); }
    inline static auto get_height(node_ptr_type node) { return node_type::pool[node].height(); }
    inline static auto get_balance_factor(node_ptr_type node) { return node_type::pool[node].balance_factor(); }
    inline static auto update(node_ptr_type node) { return node_type::pool[node].update(); }

    inline static node_ptr_type rotate_left(node_ptr_type x) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type y = get_right(x);
        node_ptr_type b = get_left(y);

        get_right(x) = b;
        get_left(y) = x;

        update(x);
        update(y);
        return y;
    }

    inline static node_ptr_type rotate_right(node_ptr_type y) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type x = get_left(y);
        node_ptr_type b = get_right(x);

        get_left(y) = b;
        get_right(x) = y;

        update(y);
        update(x);
        return x;
    }

    inline static node_ptr_type balance(node_ptr_type tree) {
        if(tree == 0) return 0;
        
        node_ptr_type tl = get_left(tree);
        node_ptr_type tr = get_right(tree);
        std::int8_t bf = get_height(tl) - get_height(tr);

		if (bf == 2) {
            if (get_balance_factor(tl) < 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                get_left(tree) = rotate_left(tl);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (get_balance_factor(tr) > 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                get_right(tree) = rotate_right(tr);
            }
            return rotate_left(tree);
        }
        else {
            update(tree);
            return tree;
        }
    }

    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        if (get_right(t) != 0) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem = duplicate_node(get_left(t));
            get_left(t) = 0;
            get_right(t) = 0;
            update(t);
            return {rem, t};
        }

        auto [rem, last] = split_last(duplicate_node(get_right(t)));
        return {join(duplicate_node(get_left(t)), t, rem), last};
    }
};

template <class Tree, bool AllowMulti = false>
class persistent_binary_tree_set {
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using key_type = node_type::key_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using iterator_type = const_binary_tree_iterator<persistent_binary_tree_set>;
private:
    friend class internal::binary_tree_root_access;
    
    node_ptr_type root;
public:
    persistent_binary_tree_set() : root(0) {}
    explicit persistent_binary_tree_set(node_ptr_type new_root) : root(new_root) {}
    
    int64_t size() const { return tree_type::get_size(root); }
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

    persistent_binary_tree_set insert(const key_type& key) const {
        iterator_type res = upper_bound(key);
        node_ptr_type ptr = node_type::make_node(key);
        auto new_root = tree_type::insert(tree_type::duplicate_node(root), res.get_idx(), ptr);
        return persistent_binary_tree_set(new_root);
    }
    
    // key をモノイドとしたときの l 以上 r 以下の要素すべての積
    key_type prod(const key_type& lx, const key_type& rx) const {
        auto current_size = node_type::pool.size();

        int64_t l = lower_bound_impl(root, lx);
        int64_t r = lower_bound_impl(root, rx);

        if(l >= r) return node_type::key_monoid::e();

        node_ptr_type nl, nm, nr;
        std::tie(nl, nm) = tree_type::split(tree_type::duplicate_node(root), l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		auto res = node_type::pool[nm].prod;

        node_type::pool.resize(current_size);

        return res;
    }

private:
    int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == 0) return 0;
		
		if(node_type::pool[tree].key < key) 
			return tree_type::get_size(tree_type::get_left(tree)) + lower_bound_impl(tree_type::get_right(tree), key) + 1;
		else
			return lower_bound_impl(tree_type::get_left(tree), key);
	}

    int64_t upper_bound_impl(node_ptr_type tree, const key_type& key) const {
        if(tree == 0) return 0;
        
        // tree->key <= key と同値
        if(!(key < node_type::pool[tree].key))
            return tree_type::get_size(tree_type::get_left(tree)) + upper_bound_impl(tree_type::get_right(tree), key) + 1;
        else 
            return upper_bound_impl(tree_type::get_left(tree), key);
    }
};

template <class Tree>
using persistent_binary_tree_multiset = persistent_binary_tree_set<Tree, true>;

} // namespace stk::experimental
