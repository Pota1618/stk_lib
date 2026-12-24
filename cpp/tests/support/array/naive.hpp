#pragma once

#include <algorithm>
#include <vector>
#include <cstddef>

namespace stk::test::array {

template<class T>
struct naive_array {
    std::vector<T> data_;

    using data_type = std::vector<T>;
    using value_type = T;
    using size_type = std::size_t;

    naive_array() = default;

    explicit naive_array(size_type n, const T& value = T{}) : data_(n, value) {}

    explicit naive_array(const std::vector<T>& data) : data_(data) {}

    size_type size() const { return data_.size(); }

    bool empty() const { return data_.empty(); }

    T get(size_type i) const { return data_.at(i); }

    void set(size_type i, const T& value) { data_.at(i) = value; }

    void insert(size_type i, const T& value) { data_.insert(data_.begin() + i, value); }

    void erase(size_type i) { data_.erase(data_.begin() + i); }

    void reverse(size_type l, size_type r) { std::reverse(data_.begin() + l, data_.begin() + r); }

    std::pair<naive_array, naive_array> split(size_type k) const {
        return std::make_pair(
            naive_array(std::vector<T>(data_.begin(), data_.begin() + k)),
            naive_array(std::vector<T>(data_.begin() + k, data_.end()))
        );
    }
    
    naive_array slice(size_type l, size_type r) const {
        return naive_array(std::vector<T>(data_.begin() + l, data_.begin() + r));
    }
    
    naive_array replace(size_type l, size_type r, const naive_array& other) const {
        std::vector<T> res(data_.begin(), data_.begin() + l);
        for(const auto& x : other.data_) res.emplace_back(x);
        std::vector<T> right(data_.begin() + r, data_.end());
        for(const auto& x : right) res.emplace_back(x);
        return naive_array(res);
    } 
    
    const std::vector<T>& data() const { return data_; }
};

} // namespace stk::test::array