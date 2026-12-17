#pragma once

#include <memory>
#include <cstdint>

namespace stk {

template <typename T, bool EnablePathCopying = false>
struct avl_tree_node {
	using key_type = T;
    using node_type = avl_tree_node;
    using node_ptr_type = std::shared_ptr<node_type>;
    key_type key;
    node_ptr_type left, right;
    std::int64_t subtree_size;
    std::int8_t subtree_height;
    
    static constexpr bool enable_path_copying = EnablePathCopying;
    
    constexpr avl_tree_node()
        : key(T()), left(nullptr), right(nullptr),
            subtree_size(0), subtree_height(0) {}
    explicit avl_tree_node(const key_type& x)
        : key(x), left(nullptr), right(nullptr),
            subtree_size(1), subtree_height(1) {}
    
	inline static std::int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
    inline static std::int8_t height(node_ptr_type node) { return node ? node->subtree_height : 0; }
    inline static std::int8_t balance_factor(node_ptr_type node) { return node ? height(node->left) - height(node->right) : 0; }
    inline void update() {
        subtree_size = size(left) + 1 + size(right);
        subtree_height = 1 + std::max(height(left), height(right));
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

        node_ptr_type x = y->left;
        node_ptr_type b = x->right;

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

        node_ptr_type y = x->right;
        node_ptr_type b = y->left;

        x->right = b;
        y->left = x;

        x->update();
        y->update();
        return y;
    }
    
    inline static node_ptr_type balance(node_ptr_type tree) {
        if(tree == nullptr) return nullptr;
        
        int bf = height(tree->left) - height(tree->right);
		if (bf == 2) {
            if (balance_factor(tree->left) < 0) {
                tree->left = rotate_left(tree->left);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (balance_factor(tree->right) > 0) {
                tree->right = rotate_right(tree->right);
            }
            return rotate_left(tree);
        }
        else {
            tree->update();
            return tree;
        }
    }
    
    inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
};

template <class T>
using persistent_avl_tree_node = avl_tree_node<T, true>;

} // namespace stk
