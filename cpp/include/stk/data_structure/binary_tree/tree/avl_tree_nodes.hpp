#pragma once

#include <memory>
#include <cstdint>

namespace stk {

template <typename T>
struct avl_tree_node {
	using key_type = T;
    using node_type = avl_tree_node;
    using node_ptr_type = std::shared_ptr<node_type>;
    key_type key;
    node_ptr_type left, right;
    std::int64_t subtree_size;
    std::int8_t subtree_height;
    
    constexpr avl_tree_node()
        : key(T()), left(nullptr), right(nullptr),
            subtree_size(0), subtree_height(0) {}
    explicit avl_tree_node(const key_type& x)
        : key(x), left(nullptr), right(nullptr),
            subtree_size(1), subtree_height(1) {}
    
	inline static std::int64_t size(node_ptr_type node) { return node ? node->subtree_size : 0; }
    inline static std::int8_t height(node_ptr_type node) { return node ? node->subtree_height : 0; }
    inline void update() {
        subtree_size = size(left) + 1 + size(right);
        subtree_height = 1 + std::max(height(left), height(right));
    }
};

} // namespace stk
