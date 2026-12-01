#pragma once

#include <cassert>
#include "BinaryTreeConcept.hpp"

template <LazyBinaryTreeConcept Tree>
class PersistentLazyBinaryTreeArray {
private:
	using key_type = Tree::key_type;
	using lazy_type = Tree::lazy_type;
	using node_type = Tree::node_type;
	using node_ptr_type = std::shared_ptr<typename Tree::node_type>;
	node_ptr_type root;
public:
	struct Iterator {
		int64_t idx;
		const PersistentLazyBinaryTreeArray* ptr;
		
		Iterator(int64_t _idx, const PersistentLazyBinaryTreeArray* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		key_type operator*() const { return ptr->get(idx); }
	};

	PersistentLazyBinaryTreeArray() : root(nullptr) {}
	explicit PersistentLazyBinaryTreeArray(node_ptr_type new_root) : root(new_root) {}
	
	int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
	key_type get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = Tree::get(root, idx);
		return node->key;
	}
	
	PersistentLazyBinaryTreeArray reverse(int64_t l, int64_t r) const {
		if(l == r) { return PersistentLazyBinaryTreeArray(node_type::duplicate_node(root)); }
		assert(l < r && 0 <= l && l < size() && 0 < r && r <= size());
		
		auto new_root = node_type::duplicate_node(root);
		
		auto [nl, nm] = Tree::split(new_root, l);
		auto [nt, nr] = Tree::split(nm, r-l);
		nt->map(node_type::lazy_monoid::e(), true);
		new_root = Tree::merge(Tree::merge(nl, nt), nr);
		return PersistentLazyBinaryTreeArray(new_root);
	}
	
	PersistentLazyBinaryTreeArray apply(int64_t l, int64_t r, const lazy_type& f) const {
		if(l >= r) return PersistentLazyBinaryTreeArray(node_type::duplicate_node(root));
		assert(0 <= l && l < size() && 0 < r && r <= size());
		
		auto new_root = node_type::duplicate_node(root);
		
		auto [nl, nm] = Tree::split(new_root, l);
		auto [nt, nr] = Tree::split(nm, r-l);
		nt->map(f, false);
		new_root = Tree::merge(Tree::merge(nl, nt), nr);
		return PersistentLazyBinaryTreeArray(new_root);
	}
	
	key_type prod(int64_t l, int64_t r) const {
		if(l >= r) return node_type::key_monoid::e();
		assert(0 <= l && l < size() && 0 < r && r <= size());
		auto [nl, nm] = Tree::split(node_type::duplicate_node(root), l);
		auto [nt, nr] = Tree::split(nm, r-l);
		auto res = nt->prod;
		// root = Tree::merge(Tree::merge(nl, nt), nr);
		return res;
	}
	
	PersistentLazyBinaryTreeArray insert(int64_t idx, const key_type& x) const {
		assert(0 <= idx && idx <= size());
		auto [l, r] = Tree::split(node_type::duplicate_node(root), idx);
		l = Tree::merge(l, std::make_shared<node_type>(x));
		auto new_root = Tree::merge(l, r);
		return PersistentLazyBinaryTreeArray(new_root);
	}
	
	PersistentLazyBinaryTreeArray erase(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto [l, m] = Tree::split(node_type::duplicate_node(root), idx);
		auto [t, r] = Tree::split(m, 1);
		auto new_root = Tree::merge(l, r);
		return PersistentLazyBinaryTreeArray(new_root);
	}
	
	PersistentLazyBinaryTreeArray duplicate() const {
		return PersistentLazyBinaryTreeArray(node_type::duplicate_node(root));
	}
	
	std::pair<PersistentLazyBinaryTreeArray, PersistentLazyBinaryTreeArray> split(int64_t k) const {
		auto [l, r] = Tree::split(node_type::duplicate_node(root), k);
		return std::make_pair(PersistentLazyBinaryTreeArray(l), PersistentLazyBinaryTreeArray(r));
	}
	
	PersistentLazyBinaryTreeArray merge(const PersistentLazyBinaryTreeArray& r) const {
		auto new_root = Tree::merge(node_type::duplicate_node(root), node_type::duplicate_node(r.root));
		return PersistentLazyBinaryTreeArray(new_root);
	}
	
	PersistentLazyBinaryTreeArray copy(const PersistentLazyBinaryTreeArray& src, int64_t src_l, int64_t dst_l, int64_t len) const {
		assert(0 <= src_l && src_l + len <= src.size());
		assert(0 <= dst_l && dst_l + len <= this->size());
		
		PersistentLazyBinaryTreeArray sl, sm, sr, dl, dm, dr;
		std::tie(sl, sm) = src.split(src_l);
		std::tie(sm, sr) = sm.split(len);
		std::tie(dl, dm) = this->split(dst_l);
		std::tie(dm, dr) = dm.split(len);
		
		return dl.merge(sm).merge(dr);
	}
};
