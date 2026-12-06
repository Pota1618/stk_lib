#include "BinaryTreeConcepts.hpp"

template <lazy_binary_tree_concept Tree>
class PersistentBinaryTreeSet {
public:
    using tree_type = Tree;
    using key_type = tree_type::key_type;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    node_ptr_type root;
    
    struct Iterator {
		int64_t idx;
		const PersistentBinaryTreeSet* ptr;
		
		Iterator(int64_t _idx, const PersistentBinaryTreeSet* _ptr) : idx(_idx), ptr(_ptr) {}
		bool operator==(const Iterator& other) const { return idx == other.idx && ptr == other.ptr; }
		bool operator!=(const Iterator& other) const { return !(*this==other); }
		void operator++() { assert(idx < node_type::size(ptr->root)); ++idx; }
		void operator--() { assert(0 < idx); --idx; }
		const key_type& operator*() const { return ptr->get(idx); }
	};
public:
    PersistentBinaryTreeSet() : root(nullptr) {}
    explicit PersistentBinaryTreeSet(node_ptr_type new_root) : root(new_root) {}
    
    int64_t size() const { return node_type::size(root); }
    int64_t begin() const { return Iterator(0, this); }
    int64_t end() const { return Iterator(size(), this); }
    
    const key_type& get(int64_t k) const {
		assert(0 <= k && k < size());
		return tree_type::get(root, k)->key;
	}
    
    std::pair<PersistentBinaryTreeSet, Iterator> insert(const key_type& key) {
        return std::make_pair(root, Iterator(0, this));
    }
};
