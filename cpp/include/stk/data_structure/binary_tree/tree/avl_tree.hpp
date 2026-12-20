#pragma once

#include <cstdint>
#include <iostream>

#include "stk/data_structure/binary_tree/internal/binary_tree_node_concepts.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree_nodes.hpp"
#include "stk/data_structure/binary_tree/internal/storage.hpp"

namespace stk {
    
template <typename Node>
void dump_tree(const typename Node::node_ptr_type& root,
               std::ostream& os = std::cerr) {
    using node_ptr_type = typename Node::node_ptr_type;

    if (!root) {
        os << "(empty)\n";
        return;
    }

    auto dfs = [&](auto& self, const node_ptr_type& node,
                   const std::string& prefix, bool is_right,
                   bool is_root) -> void {
        if (!node) return;

        if (node->right) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "    " : "|   ");
            self(self, node->right, next_prefix, true, false);
        }

        os << prefix;
        if (!is_root) {
            os << (is_right ? ",-- " : "`-- ");
        }
        os << node->key
           << " [sz=" << Node::size(node)
           << ", h=" << +(Node::height(node))
           << ", bf=" << +(Node::height(node->left) - Node::height(node->right)) << "]\n";

        if (node->left) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "|   " : "    ");
            self(self, node->left, next_prefix, false, false);
        }
    };

    dfs(dfs, root, "", false, true);
}

template <binary_tree_node_concept Node, class Allocator>
class basic_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = std::int64_t;
    using key_type = node_type::key_type;
    using allocator_type = Allocator;
    inline static allocator_type pool;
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
            pool[tl].right = join(pool.writable(pool[tl].right), node, tr);
            return balance(tl);
		}
        else {
            pool[tr].left = join(tl, node, pool.writable(pool[tr].left));
            return balance(tr);
		}
    }

    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == 0) return {0, 0};
        
        // 子を独立させる
        node_ptr_type l = pool.writable(pool[node].left);
        node_ptr_type r = pool.writable(pool[node].right);
    
        // ルートにひとつに独立させる
        pool[node].left = 0;
        pool[node].right = 0;
        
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
        pool.free(left.second);
		return merge(left.first, right.second); // [k][n-k-1]
	}

    static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == 0) return t;
		int64_t sz = pool[pool[t].left].size();
		
		if(sz > k) return get(pool[t].left, k);
		else if(sz < k) return get(pool[t].right, k - sz - 1);
		else return t;
	}

    inline static void update(node_ptr_type node) {
        pool[node].update(pool[pool[node].left], pool[pool[node].right]);
    }
    
private:
    inline static node_ptr_type rotate_left(node_ptr_type x) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type y = pool[x].right;
        node_ptr_type b = pool[y].left;

        pool[x].right = b;
        pool[y].left = x;

        update(x);
        update(y);
        return y;
    }

    inline static node_ptr_type rotate_right(node_ptr_type y) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type x = pool[y].left;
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
        if(tree == 0) return 0;
        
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
        if (pool[t].right == 0) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem = pool.writable(pool[t].left);
            pool[t].left = 0;
            pool[t].right = 0;
            update(t);
            return {rem, t};
        }

        auto [rem, last] = split_last(pool.writable(pool[t].right));
        return {join(pool.writable(pool[t].left), t, rem), last};
    }
};

template <class T>
using avl_tree = basic_avl_tree<
    persistent_avl_tree_node<T>,
    internal::unique_allocator<persistent_avl_tree_node<T>>
>;

template <monoid_concept M>
using foldable_avl_tree = basic_avl_tree<
    persistent_foldable_avl_tree_node<M>,
    internal::unique_allocator<persistent_foldable_avl_tree_node<M>>
>;

template <class T>
using persistent_avl_tree = basic_avl_tree<
    persistent_avl_tree_node<T>, 
    internal::monotonic_allocator<persistent_avl_tree_node<T>>
>;

template <monoid_concept M>
using persistent_foldable_avl_tree = basic_avl_tree<
    persistent_foldable_avl_tree_node<M>,
    internal::monotonic_allocator<persistent_foldable_avl_tree_node<M>>
>;

} // namespace stk
