#pragma once

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "internal/storage.hpp"

#include <sstream>
#include <stdexcept>

namespace stk {

template <binary_tree_concept Tree>
class binary_tree_map {
public:
	using tree_type = Tree;
	using node_type = tree_type::node_type;
	using node_ptr_type = tree_type::node_ptr_type;
	using pair_type = node_type::key_type;
	using key_type = pair_type::first_type;
	using value_type = pair_type::second_type;
	using iterator_type = binary_tree_iterator<binary_tree_map>;
	
	// unique allocator でなければパスコピーが行われる
    static constexpr bool is_persistent = !std::same_as<typename tree_type::allocator_type, internal::unique_allocator<node_type>>;
private:
	friend class internal::binary_tree_root_access;
	node_ptr_type root;
	inline static constexpr auto& pool = tree_type::pool;
	inline static constexpr node_ptr_type nil = 0;
public:
	binary_tree_map() : root(nil) {}
	
	std::int64_t size() const { return pool[root].size(); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
	
	pair_type& get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		return pool[tree_type::get(root, idx)].key;
	}
	
	value_type& at(const key_type& key) {
		iterator_type it = lower_bound(key);
		if (it == end() || (*it).first != key) {
			throw std::out_of_range("stk::map::at: key not found");
        }
		return (*it).second;
	}
	
	const value_type& at(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if (it == end() || (*it).first != key) {
            throw std::out_of_range("stk::map::at: key not found");
        }
		return (*it).second;
	}
	
	value_type& operator[](const key_type& key) {
		auto [it, b] = insert(std::make_pair(key, value_type{}));
		return (*it).second;
	}
	
	iterator_type lower_bound(const key_type& key) const {
		std::int64_t idx = lower_bound_impl(root, key);
		return idx == size() ? end() : iterator_type(idx, this);
	}
	
	iterator_type upper_bound(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if(it == end() || (*it).first != key) return it;
		else { ++it; return it; }
	}
	
	// 存在していたら上書きしない
	std::pair<iterator_type, bool> insert(const pair_type& p) {
		iterator_type res = lower_bound(p.first);
		if(res == end() || (*res).first != p.first) {
			root = tree_type::insert(root, res.get_idx(), pool.allocate(node_type(p)));
			return std::make_pair(res, true);
		}
		else {
			return std::make_pair(res, false);
		}
	}
	
	std::int64_t erase(const key_type& key) {
		iterator_type it = lower_bound(key);
		if(it == end()) return 0;
		const auto val = (*it).first;
		if(!(val < key || key < val)) {
			root = tree_type::erase(root, it.get_idx());
			return 1;
		}
		else {
			return 0;
		}
	}
	
	int64_t count(const key_type& key) const {
		iterator_type it = lower_bound(key);
		if(it == end()) return 0;
		const auto val = (*it).first;
		return !(val < key || key < val);
	}
	
private:
	int64_t lower_bound_impl(node_ptr_type tree, const key_type& key) const {
		if(tree == nil) return nil;
		
		// キーのみを比較する
		if(pool[tree].key.first < key) 
			return pool[pool[tree].left].size() + lower_bound_impl(pool[tree].right, key) + 1;
		else
			return lower_bound_impl(pool[tree].left, key);
	}
};

} // namespace stk
