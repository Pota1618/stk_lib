#pragma once

#include <cassert>
#include <cstdint>
#include <vector>
#include <iostream>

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
    
    inline ptr_type retain(ptr_type ptr) {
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

// 永続, 参照カウント方式
template <class Node>
struct reference_counting_allocator {
public:
    using ptr_type = std::int64_t;
    using node_type = Node;
    using count_type = std::uint32_t;

    std::vector<node_type> nodes;
    std::vector<count_type> refs;

private:
    ptr_type head = 0;

public:
    reference_counting_allocator()
        : nodes(1), refs(1, 0) {}

    inline ptr_type allocate(const node_type& x) {
        ptr_type ptr;

        if (head == 0) {
            ptr = ptr_type(nodes.size());
            nodes.emplace_back(x);
            refs.emplace_back(1);
        } else {
            ptr = head;
            assert(refs[ptr] == 0);
            
            head = nodes[ptr].left;

            std::destroy_at(&nodes[ptr]);
            new (&nodes[ptr]) node_type(x);
            refs[ptr] = 1;
        }

        retain(nodes[ptr].left);
        retain(nodes[ptr].right);

        return ptr;
    }
    
    // 参照を一つ増やす
    inline ptr_type retain(ptr_type ptr) {
        if (ptr != 0) ++refs[ptr];
        return ptr;
    }
    
    // 参照を一つ消費する
    inline void free(ptr_type ptr) {
        if (ptr == 0) return;

        assert(refs[ptr] > 0);
        if (--refs[ptr] != 0) return;

        ptr_type l = nodes[ptr].left;
        ptr_type r = nodes[ptr].right;
        
        assert(l != ptr && r != ptr);
        assert(l == 0 || refs[l] > 0);
        assert(r == 0 || refs[r] > 0);
        assert(l == 0 || l != r || refs[l] >= 2);

        // Intrusive Free List
        nodes[ptr].left = head;
        head = ptr;

        free(l);
        free(r);
    }

    // 参照を一つ消費して、コピーをつくる
    inline ptr_type writable(ptr_type ptr) {
        if (ptr == 0) return ptr;

        assert(refs[ptr] > 0);
        if (refs[ptr] == 1) return ptr;
        
        ptr_type res = clone(ptr);
        --refs[ptr];
        return res;
    }

    inline node_type& operator[](ptr_type ptr) {
        return nodes[ptr];
    }

    inline const node_type& operator[](ptr_type ptr) const {
        return nodes[ptr];
    }
    
private:
    // 元の参照は減らさず新しいコピーをつくる
    inline ptr_type clone(ptr_type ptr) {
        return ptr == 0 ? ptr : allocate(nodes[ptr]);
    }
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
    
    inline ptr_type retain(ptr_type ptr) {
        return ptr;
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
