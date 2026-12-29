#pragma once

#include <memory>
#include <array>
#include <vector>
#include <utility>

namespace stk {

template<typename T, size_t B = 8>
class persistent_nary_tree_array {
private:
	static_assert(B > 0);
    struct Node;
    using NodePtr = std::shared_ptr<Node>;
    struct Node {
        T val;
        std::array<NodePtr, B> ch;
    };
    
    NodePtr root = nullptr;
public:
    persistent_nary_tree_array() = default;
    explicit persistent_nary_tree_array(const std::vector<T>& v) {
        for(size_t i = 0; i < v.size(); ++i) {
            destructive_set(i, v[i]);
        }
    }
	explicit persistent_nary_tree_array(size_t n) {
		for(size_t i = 0; i < n; ++i) {
			destructive_set(i, T());
		}
	}
	explicit persistent_nary_tree_array(size_t n, T val) {
		for(size_t i = 0; i < n; ++i) {
			destructive_set(i, val);
		}
	}
    
    persistent_nary_tree_array(const persistent_nary_tree_array& other) 
        : root(other.root) {}
	
	persistent_nary_tree_array(persistent_nary_tree_array&& other) noexcept
        : root(std::exchange(other.root, nullptr)) {}
	
	void swap(persistent_nary_tree_array& other) noexcept {
		std::swap(root, other.root);
	}
	
	persistent_nary_tree_array& operator=(persistent_nary_tree_array other) {
        swap(other);
        return *this;
    }
    
    const T& get(size_t k) const { 
		NodePtr cur = root;
		while(k) {
			cur = cur->ch[k % B];
			k /= B;
		}
		return cur->val; 
	}
	
	const T& operator[](size_t k) const { return get(k); }
	
    persistent_nary_tree_array set(size_t k, const T& x) const {
        NodePtr cur = root ? std::make_shared<Node>(*root) : std::make_shared<Node>();
        persistent_nary_tree_array res(cur);
        while(k) {
            size_t i = k % B;
            cur->ch[i] = cur->ch[i] ? std::make_shared<Node>(*(cur->ch[i])) : std::make_shared<Node>();
			cur = cur->ch[i];
			k /= B;
		}
        cur->val = x;
        return res;
    }
    
private:
    void destructive_set(size_t k, const T& x) {
		NodePtr cur = root ? root : std::make_shared<Node>();
		root = cur;
        while(k) {
			size_t i = k % B;
            if(!cur->ch[i]) cur->ch[i] = std::make_shared<Node>();
            cur = cur->ch[i];
			k /= B;
        }
        cur->val = x;
    }
    
    explicit persistent_nary_tree_array(const NodePtr& root) : root(root) {}
};

} // namespace stk
