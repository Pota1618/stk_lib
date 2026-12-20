#pragma once

#include <set>
#include <cstdint>

namespace stk::test::set {

template <class T, class Set = std::set<T>>
struct naive_set {
    Set data_;
    
    using data_type = Set;
    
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

template <class T>
using naive_multiset = naive_set<T, std::multiset<T>>;

} // namespace stk::test::set
