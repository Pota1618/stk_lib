#pragma once

#include <set>

namespace stk::test::set {

template <class T>
struct naive_set {
    std::set<T> data_;
    
    using data_type = std::set<T>;
    using iterator_type = std::set<T>::iterator;
    
    naive_set(const data_type& data) : data_(data) {}
    
    auto insert(const T& x) {
        return data_.insert(x);
    }
    auto erase(const T& x) {
        return data_.erase(x);
    }
};

} // namespace stk::test::set
