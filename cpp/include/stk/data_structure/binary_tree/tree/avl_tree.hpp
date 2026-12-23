#pragma once

#include <cstdint>
#include <iostream>

#include "stk/data_structure/binary_tree/internal/binary_tree_node_concepts.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree_nodes.hpp"
#include "stk/data_structure/binary_tree/internal/storage.hpp"

namespace stk {

template <binary_tree_node_concept Node, class Allocator>
class basic_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = node_type::node_ptr_type;
    using key_type = node_type::key_type;
    using allocator_type = Allocator;
    inline static allocator_type pool;
    inline static constexpr node_ptr_type nil = 0;
public:
    static node_ptr_type join(node_ptr_type tl, node_ptr_type node, node_ptr_type tr) {
        std::int8_t bf = pool[tl].height() - pool[tr].height();
		if (-1 <= bf && bf <= 1) {
            pool[node].left = tl;
            pool[node].right = tr;
            update(node);
            return node;
		}
        else if (bf > 0) {
            tl = prepare(tl); // tl の右をコピー
            pool[tl].right = join(pool[tl].right, node, tr);
            return balance(tl);
		}
        else {
            tr = prepare(tr); // tr の左をコピー
            pool[tr].left = join(tl, node, pool[tr].left);
            return balance(tr);
		}
    }

    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == nil) return {nil, nil};
        
        // 子を独立させる (両方をコピー)
        node = prepare(node);
        node_ptr_type l = pool[node].left;
        node_ptr_type r = pool[node].right;
    
        // ルートにひとつに独立させる
        pool[node].left = nil;
        pool[node].right = nil;
        
		auto lsize = pool[l].size();
		if (index < lsize) {
			auto [tl, tr] = split(l, index);
			return {tl, join(tr, node, r)};
		}
        else if (index > lsize) {
			auto [tl, tr] = split(r, index - lsize - 1);
			return {join(l, node, tl), tr};
		} 
        else {
            return {l, join(nil, node, r)};
        }
	}

    static node_ptr_type merge(node_ptr_type tl, node_ptr_type tr) {
        if(tl == nil) return tr;
        if(tr == nil) return tl;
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
        pool.free(left.second);
		return merge(left.first, right.second); // [k][n-k-1]
	}

    static node_ptr_type get(node_ptr_type t, int64_t k) {
        if(t == nil) return nil;
        t = prepare(t);
		int64_t sz = pool[pool[t].left].size();
		
		if(sz > k) return get(pool[t].left, k);
		else if(sz < k) return get(pool[t].right, k - sz - 1);
		else return t;
	}
    
    static value_type get(node_id t, int k,lazy_type acc) {
        const auto& nd = pool[t];

        if (is_leaf(t))
            return mapping(acc, nd.value);

        acc = composition(acc, nd.lazy);

        auto s = pool[nd.left].size;

        if (k < s) return get(nd.left, k, acc);
        else return get(nd.right, k - s, acc);
    }

    inline static void update(node_ptr_type node) {
        pool[node].update(pool[pool[node].left], pool[pool[node].right]);
    }
    
    // 自身を writable にし、必要な遅延伝播を行う。子の書き換え可能性は保証しない。
    inline static node_ptr_type prepare(node_ptr_type t) {
        if(t == nil) return nil;
        
        t = pool.writable(t);
        
        if constexpr (lazy_binary_tree_node_concept<node_type>) {
            auto l = pool.writable(pool[t].left);
            auto r = pool.writable(pool[t].right);

            pool[t].left = l;
            pool[t].right = r;
            
            pool[t].propagate(pool[l], pool[r]);
        }
        
        return t;
    }
    
private:
    /*
    // 左回転: x の右子 y を新しい根にして返す
    //   x                  y
    //  / \                / \
    // A   y     --->     x   C
    //    / \            / \
    //   B   C          A   B
    */
    inline static node_ptr_type rotate_left(node_ptr_type x) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type y = pool[x].right;
        // y の lazy が x にかかるとこまるので解消しておく
        y = prepare(y);
        node_ptr_type b = pool[y].left;

        pool[x].right = b;
        pool[y].left = x;

        update(x);
        update(y);
        return y;
    }

    /*
    // 右回転: y の左子 x を新しい根にして返す
    //     y              x
    //    / \            / \
    //   x   C   --->   A   y
    //  / \                / \
    // A   B              B   C
    */
    inline static node_ptr_type rotate_right(node_ptr_type y) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type x = pool[y].left;
        x = prepare(x);
        node_ptr_type b = pool[x].right;

        pool[y].left = b;
        pool[x].right = y;
        
        update(y);
        update(x);
        return x;
    }
    
    inline static std::int8_t balance_factor(node_ptr_type tree) {
        return pool[pool[tree].left].height() - pool[pool[tree].right].height();
    }
    
    inline static node_ptr_type balance(node_ptr_type tree) {
        if(tree == nil) return nil;
        
        node_ptr_type tl = pool[tree].left;
        node_ptr_type tr = pool[tree].right;
        std::int8_t bf = balance_factor(tree);

		if (bf == 2) {
            if (balance_factor(tl) < 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                pool[tree].left = rotate_left(tl);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (balance_factor(tr) > 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                pool[tree].right = rotate_right(tr);
            }
            return rotate_left(tree);
        }
        else {
            update(tree);
            return tree;
        }
    }

    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        t = prepare(t);
        auto l = pool[t].left;
        auto r = pool[t].right;
    
        if (r == nil) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            // 右は空なので代入の必要なし
            pool[t].left = nil;
            update(t);
            return {l, t};
        }

        auto [rem, last] = split_last(r);
        return {join(l, t, rem), last};
    }
};

template <class T>
using avl_tree = basic_avl_tree<
    avl_tree_node<T>,
    internal::unique_allocator<avl_tree_node<T>>
>;

template <monoid_concept M>
using foldable_avl_tree = basic_avl_tree<
    foldable_avl_tree_node<M>,
    internal::unique_allocator<foldable_avl_tree_node<M>>
>;

template <map_monoid_concept MM>
using lazy_avl_tree = basic_avl_tree<
    lazy_avl_tree_node<MM>,
    internal::unique_allocator<lazy_avl_tree_node<MM>>
>;

template <map_monoid_concept MM>
using reversible_lazy_avl_tree = basic_avl_tree<
    reversible_lazy_avl_tree_node<MM>,
    internal::unique_allocator<reversible_lazy_avl_tree_node<MM>>
>;

template <class T>
using persistent_avl_tree = basic_avl_tree<
    avl_tree_node<T>, 
    internal::monotonic_allocator<avl_tree_node<T>>
>;

template <monoid_concept M>
using persistent_foldable_avl_tree = basic_avl_tree<
    foldable_avl_tree_node<M>,
    internal::monotonic_allocator<foldable_avl_tree_node<M>>
>;

template <map_monoid_concept MM>
using persistent_lazy_avl_tree = basic_avl_tree<
    lazy_avl_tree_node<MM>,
    internal::monotonic_allocator<lazy_avl_tree_node<MM>>
>;

template <map_monoid_concept MM>
using persistent_reversible_lazy_avl_tree = basic_avl_tree<
    reversible_lazy_avl_tree_node<MM>,
    internal::monotonic_allocator<reversible_lazy_avl_tree_node<MM>>
>;

} // namespace stk
