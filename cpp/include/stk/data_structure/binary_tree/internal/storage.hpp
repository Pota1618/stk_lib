#pragma once

namespace stk::internal {

template <class Allocator>
struct allocator_rollback {
    Allocator& alloc_;
    std::int64_t sz;
    allocator_rollback(Allocator& alloc) : alloc_(alloc), sz(alloc_.nodes.size()) {}
    ~allocator_rollback() { alloc_.nodes.resize(sz); }
};
    
// 永続, 全履歴保持
template <class Node>
struct monotonic_allocator {
public:
    using ptr_type = std::int64_t;
    using node_type = Node;
    std::vector<node_type> nodes;
    
public:
    monotonic_allocator() : nodes(1) {}
    
    inline ptr_type allocate(const node_type& x) {
        ptr_type ptr = ptr_type(nodes.size());
        nodes.emplace_back(x);
        return ptr;
    }
    
    inline void free(ptr_type) {} 
    
    inline ptr_type writable(ptr_type ptr) {
        return clone(ptr);
    }
    
    inline ptr_type clone(ptr_type ptr) {
        return ptr == 0 ? ptr : allocate(nodes[ptr]);
    }
    
    inline node_type& operator[](ptr_type ptr) { return nodes[ptr]; }
    inline const node_type& operator[](ptr_type ptr) const { return nodes[ptr]; }
};

// 非永続
template <class Node>
struct unique_allocator {
public:
    using ptr_type = std::int64_t;
    using node_type = Node;
    std::vector<node_type> nodes;
    std::vector<ptr_type> free_address;
    
public:
    unique_allocator() : nodes(1) {}
    
    inline ptr_type allocate(const node_type& x) {
        if(free_address.empty()) {
            ptr_type res = ptr_type(nodes.size());
            nodes.emplace_back(x);
            return res;
        }
        
        ptr_type res = free_address.back();
        free_address.pop_back();
        
        // 部分木を遅延解放する
        free(nodes[res].left);
        free(nodes[res].right);
        
        std::destroy_at(&nodes[res]);
        new (&nodes[res]) node_type(x);
        return res;
    }
    
    inline void free(ptr_type ptr) {
        if(ptr != 0) free_address.emplace_back(ptr);
    }
    
    inline ptr_type writable(ptr_type ptr) {
        return ptr;
    }
    
    inline node_type& operator[](ptr_type ptr) { return nodes[ptr]; }
    inline const node_type& operator[](ptr_type ptr) const { return nodes[ptr]; }

};

} // namespace stk::internal
