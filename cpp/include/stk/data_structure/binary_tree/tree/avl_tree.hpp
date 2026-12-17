#pragma once

#include <cstdint>
#include <iostream>

#include "stk/data_structure/binary_tree/internal/binary_tree_node_concepts.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree_nodes.hpp"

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
           << " [sz=" << node->subtree_size
           << ", h=" << node->subtree_height
           << ", bf=" << +Node::balance_factor(node) << "]\n";

        if (node->left) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "|   " : "    ");
            self(self, node->left, next_prefix, false, false);
        }
    };

    dfs(dfs, root, "", false, true);
}

template <binary_tree_node_concept Node>
class basic_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = node_type::node_ptr_type;
public:
    static node_ptr_type join(node_ptr_type tree_left, node_ptr_type node, node_ptr_type tree_right) {
        std::int8_t bf = node_type::height(tree_left) - node_type::height(tree_right);
		if (-1 <= bf && bf <= 1) {
			node->left = tree_left;
			node->right = tree_right;
			node->update();
            return node;
		} else if (bf > 0) {
			tree_left->right = join(tree_left->right, node, tree_right);
			return node_type::balance(tree_left);
		} else {
            tree_right->left = join(tree_left, node, tree_right->left);
			return node_type::balance(tree_right);
		}
    }
    
    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == nullptr) return {nullptr, nullptr};
		node_ptr_type l = node->left;
		node_ptr_type r = node->right;
		node->left = node->right = nullptr;
        
		int lsize = node_type::size(l);
        
		if (index < lsize) {
			auto [tl, tr] = split(l, index);
			return std::make_pair(tl, join(tr, node, r));
		}
        else if (index > lsize) {
			auto tmp = split(r, index - lsize - 1);
			return std::make_pair(join(l, node, tmp.first), tmp.second);
		} 
        else {
            return std::make_pair(l, join(nullptr, node, r));
        }
	}
    
    static node_ptr_type merge(node_ptr_type tl, node_ptr_type tr) {
        if(tl == nullptr) return tr;
        if(tr == nullptr) return tl;
        auto [tl2, mid] = split_last(tl);
        return join(tl2, mid, tr);
    }
    
    static node_ptr_type insert(node_ptr_type t, std::int64_t k, node_ptr_type node) {
		std::pair<node_ptr_type, node_ptr_type> p = split(t, k);
		return join(p.first, node, p.second);
	}
    
    static node_ptr_type erase(node_ptr_type t, int64_t k) {
		std::pair<node_ptr_type, node_ptr_type> right = split(t, k + 1); // [k][1],[n-k-1]
		std::pair<node_ptr_type, node_ptr_type> left = split_last(right.first); // [k],[1]
		return merge(left.first, right.second); // [k][n-k-1]
	}
	
	static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == nullptr) return t;
		int64_t sz = Node::size(t->left);
		
		if(sz > k) return get(t->left, k);
		else if(sz < k) return get(t->right, k - sz - 1);
		else return t;
	}
    
private:
    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        if (!t->right) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem = t->left;
            node_ptr_type last = t;
            last->left = nullptr;
            last->right = nullptr;
            last->update();
            return {rem, last};
        }

        auto [rem, last] = split_last(t->right);
        // 左部分木 t->left、中間ノード clone(t)、右の残り rem を join で再結合
        return {join(t->left, t, rem), last};
    }
};

template <class T>
using avl_tree = basic_avl_tree<avl_tree_node<T, false>>;

} // namespace stk
