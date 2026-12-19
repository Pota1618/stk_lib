#pragma once

#include <set>
#include <cstdint>

namespace stk::test::set {

template <class T>
struct naive_set {
    std::set<T> data_;
    
    using data_type = std::set<T>;
    
    naive_set(const data_type& data) : data_(data) {}
    
    auto insert(const T& x) {
        return data_.insert(x);
    }
    auto erase(const T& x) {
        return (std::int64_t)data_.erase(x);
    }
    std::int64_t count(const T& x) {
        return (std::int64_t) data_.count(x);
    }
    
    auto lower_bound(const T& x) {
        return data_.lower_bound(x);
    }
    
    int64_t size() { return (int64_t)data_.size(); }
    
};

} // namespace stk::test::set
