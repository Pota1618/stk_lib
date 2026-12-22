#pragma once

#include <map>
#include <cstdint>

namespace stk::test::map {

template <class Key, class Value, class Map = std::map<Key, Value>>
struct naive_map {
    Map data_;
    
    using data_type = Map;
    
    naive_map(const data_type& data) : data_(data) {}
    
    auto insert(const std::pair<Key, Value>& x) {
        return data_.insert(x);
    }
	auto& operator[](const Key& key) {
		return data_[key];
	}
    auto erase(const Key& x) {
        return (std::int64_t)data_.erase(x);
    }
    std::int64_t count(const Key& x) {
        return (std::int64_t) data_.count(x);
    }
    auto at(const Key& x) {
        return data_.at(x);
    }
    
    auto lower_bound(const Key& x) {
        return data_.lower_bound(x);
    }
    
    int64_t size() { return (int64_t)data_.size(); }
};

} // namespace stk::test::map
