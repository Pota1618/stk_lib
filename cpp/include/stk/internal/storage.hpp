#pragma once

// オブジェクトの保持方法やメモリレイアウトに関する機能

#include <type_traits>
#include <vector>
#include <cstdint>

namespace stk::internal {

// std::monostate と違って同じアドレスに配置できる可能性があるからあえてこれを定義する
template<class Tag = void>
struct empty {};

template<bool Enabled, class T, class Tag = T>
using conditional_member_t = std::conditional_t<Enabled, T, empty<Tag>>;

template <class T>
class memory_allocator {
public:
    using ptr_type = std::int64_t;
    using cnt_type = std::uint32_t;
private:
    std::vector<T> pool_;
    std::vector<ptr_type> free_address_;
public:
    struct rollback {
        memory_allocator& alloc_;
        std::int64_t sz;
        rollback(memory_allocator& alloc) : alloc_(alloc), sz(alloc_.pool_size()) {}
        ~rollback() { alloc_.pool_.resize(sz); }
    };
public:
    memory_allocator() : pool_() {}
    explicit memory_allocator(const std::vector<T>& vec) : 
        pool_(vec), free_address_() {}
    
    inline void erase(ptr_type ptr) { free_address_.emplace_back(ptr); }
    
    ptr_type insert(const T& x) {
        if(free_address_.empty()) {
            ptr_type res = ptr_type(pool_.size());
            pool_.emplace_back(x);
            return res;
        }
        else {
            ptr_type ptr = free_address_.back();
            free_address_.pop_back();
            pool_[ptr] = x;
            return ptr;
        }
    }
    
    inline std::int64_t pool_size() { return (std::int64_t)pool_.size(); }
    inline void free(ptr_type ptr) { free_address_.emplace_back(ptr); }
    
    inline T& get(ptr_type ptr) { return pool_[ptr]; }
    inline const T& get(ptr_type ptr) const { return pool_[ptr]; }
    
    inline T& operator[](ptr_type ptr) { return pool_[ptr]; }
    inline const T& operator[](ptr_type ptr) const { return pool_[ptr]; } 
};

} // namespace stk::internal