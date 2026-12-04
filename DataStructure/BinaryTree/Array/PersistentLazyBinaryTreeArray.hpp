#pragma once

#include <cassert>
#include "../internal/BinaryTreeConcepts.hpp"
#include "../Array/LazyBinaryTreeArray.hpp"

// template <PersistentLazyBinaryTreeConcept Tree>
// class PersistentLazyBinaryTreeArray : public LazyBinaryTreeArray<Tree> {
	
// };

template <PersistentLazyBinaryTreeConcept Tree>
class PersistentLazyBinaryTreeArray {
public:
	using tree_type = Tree;
	using key_type = tree_type::key_type;
	using lazy_type = tree_type::lazy_type;
	using node_type = tree_type::node_type;
	using node_ptr_type = std::shared_ptr<typename tree_type::node_type>;
private:
	node_ptr_type root;
	static inline LazyBinaryTreeArray<Tree> tree;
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
	explicit PersistentLazyBinaryTreeArray(const std::vector<key_type>& vec) : root(nullptr) {
		root = LazyBinaryTreeArray<Tree>(vec).get_root();
	}
	
	int64_t size() const { return node_type::size(root); }
	Iterator begin() const { return Iterator(0, this); }
	Iterator end() const { return Iterator(size(), this); }
	
	key_type get(int64_t idx) const {
		assert(0 <= idx && idx < size());
		auto node = tree_type::get(root, idx);
		return node->key;
	}
	
	PersistentLazyBinaryTreeArray reverse(int64_t l, int64_t r) const requires ReversibleBinaryTreeConcept<tree_type> {
		tree.set_root(node_type::duplicate_node(root));
		tree.reverse(l, r);
		return PersistentLazyBinaryTreeArray(tree.get_root());
	}
	
	PersistentLazyBinaryTreeArray apply(int64_t l, int64_t r, const lazy_type& f) const {
		tree.set_root(node_type::duplicate_node(root));
		tree.apply(l, r, f);
		return PersistentLazyBinaryTreeArray(tree.get_root());
	}
	
	key_type prod(int64_t l, int64_t r) const {
		tree.set_root(node_type::duplicate_node(root));
		return tree.prod(l, r);
	}
	
	PersistentLazyBinaryTreeArray insert(int64_t idx, const key_type& x) const {
		tree.set_root(node_type::duplicate_node(root));
		tree.insert(idx, x);
		return PersistentLazyBinaryTreeArray(tree.get_root());
	}
	
	PersistentLazyBinaryTreeArray erase(int64_t idx) const {
		tree.set_root(node_type::duplicate_node(root));
		tree.erase(idx);
		return PersistentLazyBinaryTreeArray(tree.get_root());
	}
	
	PersistentLazyBinaryTreeArray set(int64_t idx, const key_type& x) const {
		tree.set_root(node_type::duplicate_node(root));
		tree.set(idx, x);
		return PersistentBinaryTreeArray(tree.get_root());
	}
	
	PersistentLazyBinaryTreeArray duplicate() const {
		return PersistentLazyBinaryTreeArray(node_type::duplicate_node(root));
	}
	
	std::pair<PersistentLazyBinaryTreeArray, PersistentLazyBinaryTreeArray> split(int64_t k) const {
		auto [l, r] = tree_type::split(node_type::duplicate_node(root), k);
		return std::make_pair(PersistentLazyBinaryTreeArray(l), PersistentLazyBinaryTreeArray(r));
	}
	
	PersistentLazyBinaryTreeArray merge(const PersistentLazyBinaryTreeArray& r) const {
		auto new_root = tree_type::merge(node_type::duplicate_node(root), node_type::duplicate_node(r.root));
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
