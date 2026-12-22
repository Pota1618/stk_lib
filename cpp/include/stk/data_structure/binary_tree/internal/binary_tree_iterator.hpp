#pragma once

#include "binary_tree_root_access.hpp"
#include <cassert>

namespace stk {

template <class DataStructure>
class const_binary_tree_iterator;

// イテレータを参照して値を書き換えられるもの
template <class DataStructure>
class binary_tree_iterator : private internal::binary_tree_root_access {
private:
    using tree_type = DataStructure::tree_type;
    using node_type = tree_type::node_type;

    friend class const_binary_tree_iterator<DataStructure>;
    std::int64_t idx;
    const DataStructure* ptr;
public:
    binary_tree_iterator(int64_t _idx, const DataStructure* _ptr) : idx(_idx), ptr(_ptr) {}
    bool operator==(const binary_tree_iterator& other) const { return idx == other.idx && ptr == other.ptr; }
    bool operator!=(const binary_tree_iterator& other) const { return !(*this==other); }
    void operator++() { assert(idx < get_pool(*ptr)[get_root(*ptr)].size()); ++idx; }
    void operator--() { assert(0 < idx); --idx; }
    // ここが参照を返すのが唯一の違い
    node_type::key_type& operator*() {
        return get_pool(*ptr)[tree_type::get(get_root(*ptr), idx)].key;
    }
    const node_type::key_type& operator*() const { return ptr->get(idx); }
    
    std::int64_t get_idx() const { return idx; }
};

// イテレータを通して書き換えられると困る場合はこっちを使う
template <class DataStructure>
class const_binary_tree_iterator : private internal::binary_tree_root_access {
private:
    using tree_type = DataStructure::tree_type;
    using node_type = tree_type::node_type;

    std::int64_t idx;
    const DataStructure* ptr;
public:
    const_binary_tree_iterator(int64_t _idx, const DataStructure* _ptr) : idx(_idx), ptr(_ptr) {}
    const_binary_tree_iterator(const binary_tree_iterator<DataStructure>& it) : idx(it.get_idx()), ptr(it.ptr) {}
    bool operator==(const const_binary_tree_iterator& other) const { return idx == other.idx && ptr == other.ptr; }
    bool operator!=(const const_binary_tree_iterator& other) const { return !(*this==other); }
    void operator++() { assert(idx < get_pool(*ptr)[get_root(*ptr)].size()); ++idx; }
    void operator--() { assert(0 < idx); --idx; }
    // const 参照しか返さない
    // node_type::key_type& operator*() { return ptr->get(idx); }
    const node_type::key_type& operator*() const { return ptr->get(idx); }
    
    std::int64_t get_idx() const { return idx; }
};

} // namespace stk
