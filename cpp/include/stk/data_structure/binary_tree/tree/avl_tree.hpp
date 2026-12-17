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
           << ", bf=" << +(Node::height(node->left) - Node::height(node->right)) << "]\n";

        if (node->left) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "|   " : "    ");
            self(self, node->left, next_prefix, false, false);
        }
    };

    dfs(dfs, root, "", false, true);
}

template <binary_tree_node_concept Node, bool EnablePathCopying>
class basic_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = node_type::node_ptr_type;
    static constexpr bool enable_path_copying = EnablePathCopying;
public:
    static node_ptr_type join(node_ptr_type tree_left, node_ptr_type node, node_ptr_type tree_right) {
        std::int8_t bf = node_type::height(tree_left) - node_type::height(tree_right);
		if (-1 <= bf && bf <= 1) {
			node->left = tree_left;
			node->right = tree_right;
			node->update();
            return node;
		} else if (bf > 0) {
            if constexpr (enable_path_copying)
			    tree_left->right = join(duplicate_node(tree_left->right), node, tree_right);
			else
                tree_left->right = join(tree_left->right, node, tree_right);
			return balance(tree_left);
		} else {
            if constexpr (enable_path_copying)
                tree_right->left = join(tree_left, node, duplicate_node(tree_right->left));
            else
                tree_right->left = join(tree_left, node, tree_right->left);
			return balance(tree_right);
		}
    }
    
    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == nullptr) return {nullptr, nullptr};
        
        // 子を独立させる
        node_ptr_type l, r;
        if constexpr (enable_path_copying) {
            l = duplicate_node(node->left);
            r = duplicate_node(node->right);
        }
        else {
            l = node->left;
            r = node->right;
        }
        
        // ルートにひとつに独立させる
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
    
    inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
    
private:
    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        if (!t->right) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem;
            if constexpr (enable_path_copying)
                rem = duplicate_node(t->left);
            else
                rem = t->left;
            t->left = nullptr;
            t->right = nullptr;
            t->update();
            return {rem, t};
        }

        if constexpr (enable_path_copying) {
            auto [rem, last] = split_last(duplicate_node(t->right));
            return {join(duplicate_node(t->left), t, rem), last};
        }
        else {
            auto [rem, last] = split_last(t->right);
            return {join(t->left, t, rem), last};
        }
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
        if (!y || !y->left) return y;

        node_ptr_type x, b;
        if constexpr (enable_path_copying) {
            x = duplicate_node(y->left);
            b = duplicate_node(x->right);
        }
        else {
            x = y->left;
            b = x->right;
        }

        y->left = b;
        x->right = y;

        y->update();
        x->update();
        return x;
    }
    
    /*
    // 左回転: x の右子 y を新しい根にして返す
    //   x                  y
    //  / \                / \
    // A   y     --->     x   C
    //    / \            / \
    //   B   C          A   B
    */
    inline static node_ptr_type rotate_left(node_ptr_type x) {
        if (!x || !x->right) return x;

        node_ptr_type y, b;
        if constexpr (enable_path_copying) {
            y = duplicate_node(x->right);
            b = duplicate_node(y->left);
        }
        else {
            y = x->right;
            b = y->left;
        }

        x->right = b;
        y->left = x;

        x->update();
        y->update();
        return y;
    }
    
    static node_ptr_type balance(node_ptr_type tree) {
        if(tree == nullptr) return nullptr;
        
        std::int8_t bf = node_type::height(tree->left) - node_type::height(tree->right);
		if (bf == 2) {
            if (node_type::height(tree->left->left) - node_type::height(tree->left->right) < 0) {
                if constexpr (enable_path_copying)
                    tree->left = rotate_left(duplicate_node(tree->left));
                else
                    tree->left = rotate_left(tree->left);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (node_type::height(tree->right->left) - node_type::height(tree->right->right) > 0) {
                if constexpr (enable_path_copying)
                    tree->right = rotate_right(duplicate_node(tree->right));
                else
                    tree->right = rotate_right(tree->right);
            }
            return rotate_left(tree);
        }
        else {
            tree->update();
            return tree;
        }
    }
};

template <class T>
using avl_tree = basic_avl_tree<avl_tree_node<T>, false>;

template <class T>
using persistent_avl_tree = basic_avl_tree<avl_tree_node<T>, true>;

} // namespace stk
