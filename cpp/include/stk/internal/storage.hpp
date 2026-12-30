#pragma once

// オブジェクトの保持方法やメモリレイアウトに関する機能

#include <type_traits>
#include <vector>
#include <cstdint>
#include <utility>

namespace stk::internal {

// std::monostate と違って同じアドレスに配置できる可能性があるからあえてこれを定義する
template<class Tag = void>
struct empty {};

template<bool Enabled, class T, class Tag = T>
using conditional_member_t = std::conditional_t<Enabled, T, empty<Tag>>;

template <class T>
class pool_allocator {
public:
    using value_type = T;
    using ptr_type = std::int64_t;

private:
    std::vector<value_type> data;
    std::vector<ptr_type> free_address;

public:
    pool_allocator() : data(1) {}
    
    template <class... Args>
    ptr_type allocate(Args&&... args) {
        if (free_address.empty()) {
            ptr_type ptr = static_cast<ptr_type>(data.size());
            data.emplace_back(std::forward<Args>(args)...);
            return ptr;
        }

        ptr_type ptr = free_address.back();
        data[ptr] = value_type(std::forward<Args>(args)...);
        free_address.pop_back();

        return ptr;
    }

    void free(ptr_type ptr) {
        if (ptr != 0) free_address.push_back(ptr);
    }

    value_type& operator[](ptr_type ptr) {
        return data[ptr];
    }

    const value_type& operator[](ptr_type ptr) const {
        return data[ptr];
    }

    void reserve(std::size_t n) {
        data.reserve(n + 1);
    }
};

} // namespace stk::internal