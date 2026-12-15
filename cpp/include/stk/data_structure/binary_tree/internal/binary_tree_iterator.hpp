#pragma once

#include "binary_tree_root_access.hpp"

namespace stk {

template <class DataStructure>
class binary_tree_iterator : private internal::binary_tree_root_access {
private:
    using tree_type = DataStructure::tree_type;
    using node_type = tree_type::node_type;

    std::int64_t idx;
    const DataStructure* ptr;
public:
    binary_tree_iterator(int64_t _idx, const DataStructure* _ptr) : idx(_idx), ptr(_ptr) {}
    bool operator==(const binary_tree_iterator& other) const { return idx == other.idx && ptr == other.ptr; }
    bool operator!=(const binary_tree_iterator& other) const { return !(*this==other); }
    void operator++() { assert(idx < node_type::size(get_root(*ptr))); ++idx; }
    void operator--() { assert(0 < idx); --idx; }
    const node_type::key_type& operator*() const { return ptr->get(idx); }
    
    std::int64_t get_idx() const { return idx; }
};

} // namespace stk
