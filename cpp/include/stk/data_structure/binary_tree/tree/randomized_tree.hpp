#pragma once

#include <utility>
#include <memory>
#include <cstdint>

#include "randomized_tree_nodes.hpp"

namespace stk {

template <binary_tree_node_concept Node, bool EnablePathCopying>
class basic_randomized_tree {
public:
	using node_type = Node;
	using node_ptr_type = std::shared_ptr<node_type>;
	static constexpr bool enable_path_copying = EnablePathCopying;
public:
	static uint64_t xor_shift() {
		static uint64_t x = 123456789, y = 362436069, z = 521288629, w = 88675123;
		uint64_t t = (x ^ (x << 11)); x = y; y = z; z = w;
		return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
	}
	
	static node_ptr_type merge(node_ptr_type l, node_ptr_type r) {
		if(l == nullptr) return r;
		if(r == nullptr) return l;
		
		if(xor_shift() % (uint64_t)(Node::size(l) + Node::size(r)) < (uint64_t)Node::size(l)) {
			if constexpr (enable_path_copying) 
				l->right = merge(duplicate_node(l->right), r);
			else 
				l->right = merge(l->right, r);
			l->update();
			return l;
		}
		else {
			if constexpr (enable_path_copying)
				r->left = merge(l, duplicate_node(r->left));
			else
				r->left = merge(l, r->left);
			r->update();
			return r;
		}
	}
	
	// split tree into [k elements] and [(size(tree) - k) elements]
	static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type tree, int64_t k) {
		if(tree == nullptr) return std::make_pair(nullptr, nullptr);
		if(k <= Node::size(tree->left)) {
			// 左のノードからから k 個切り離す
			auto p = [&]() {
				if constexpr (enable_path_copying) 
					return split(duplicate_node(tree->left), k);
				else
					return split(tree->left, k);
			}();
			// あまりを元の木につなげなおす
			tree->left = p.second;
			// つなぎなおされたノードをアップデート
			tree->update();
			// (切り離した k 個, あまりをつなぎなおした元の木)
			return std::make_pair(p.first, tree);
		}
		else {
			// left 側の個数 + t (一個)だけでは足りないため、right から k-left.size 個必要
			// 右側のノードから k - left.size - 1 個切り離す
			// -1 は、t を最後にプラスするため
			auto p = [&]() {
				if constexpr (enable_path_copying)
					return split(duplicate_node(tree->right), k - Node::size(tree->left) - 1);
				else
					return split(tree->right, k - Node::size(tree->left) - 1);
			}();
			// t.left 側を全部使うので、right に切り離した分をつなげる
			tree->right = p.first;
			// つなぎなおされたノードをアップデート
			tree->update();
			// ([left & 今切り離した right 側のうち、k-left.size-1 個], あまり)
			return std::make_pair(tree, p.second);
		}
	}
	
	// k 番目に値を挿入して, ルートを返す
	static node_ptr_type insert(node_ptr_type t, int64_t k, node_ptr_type node) {
		std::pair<node_ptr_type, node_ptr_type> p = split(t, k);
		return merge(merge(p.first, node), p.second);
	}
	
	// k 番目の要素を削除, ルートを返す
	static node_ptr_type erase(node_ptr_type t, int64_t k) {
		std::pair<node_ptr_type, node_ptr_type> right = split(t, k + 1); // [k][1],[n-k-1]
		std::pair<node_ptr_type, node_ptr_type> left = split(right.first, k); // [k][1]
		return merge(left.first, right.second); // [k][n-k-1]
	}
	
	static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == nullptr) return t;
		int64_t sz = Node::size(t->left);
		
		if(sz > k) return get(t->left, k);
		else if(sz < k) return get(t->right, k - sz - 1);
		else return t;
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
};

template <lazy_binary_tree_node_concept Node, bool EnablePathCopying>
class basic_lazy_randomized_tree {
public:
	using node_type = Node;
	using node_ptr_type = std::shared_ptr<node_type>;
	static constexpr bool enable_path_copying = EnablePathCopying;
public:
	static uint64_t xor_shift() {
		static uint64_t x = 123456789, y = 362436069, z = 521288629, w = 88675123;
		uint64_t t = (x ^ (x << 11)); x = y; y = z; z = w;
		return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
	}
	
	static node_ptr_type merge(node_ptr_type l, node_ptr_type r) {
		if(l == nullptr) return r;
		if(r == nullptr) return l;
		
		if(xor_shift() % (uint64_t)(Node::size(l) + Node::size(r)) < (uint64_t)Node::size(l)) {
			if constexpr (enable_path_copying) {
				l->left = duplicate_node(l->left);
				l->right = duplicate_node(l->right);
			}
			l->propagate();
			l->right = merge(l->right, r);
			l->update();
			return l;
		}
		else {
			if constexpr (enable_path_copying) {
				r->left = duplicate_node(r->left);
				r->right = duplicate_node(r->right);
			}
			r->propagate();
			r->left = merge(l, r->left);
			r->update();
			return r;
		}
	}
	
	// split tree into [k elements] and [(size(tree) - k) elements]
	static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type tree, int64_t k) {
		if(tree == nullptr) return std::make_pair(nullptr, nullptr);
		if constexpr (enable_path_copying) {
			tree->left = duplicate_node(tree->left);
			tree->right = duplicate_node(tree->right);
		}
		tree->propagate();
		if(k <= Node::size(tree->left)) {
			// 左のノードからから k 個切り離す
			auto p = split(tree->left, k);
			// あまりを元の木につなげなおす
			tree->left = p.second;
			// つなぎなおされたノードをアップデート
			tree->update();
			// (切り離した k 個, あまりをつなぎなおした元の木)
			return std::make_pair(p.first, tree);
		}
		else {
			// left 側の個数 + t (一個)だけでは足りないため、right から k-left.size 個必要
			// 右側のノードから k - left.size - 1 個切り離す
			// -1 は、t を最後にプラスするため
			auto p = split(tree->right, k - Node::size(tree->left) - 1);
			// t.left 側を全部使うので、right に切り離した分をつなげる
			tree->right = p.first;
			// つなぎなおされたノードをアップデート
			tree->update();
			// ([left & 今切り離した right 側のうち、k-left.size-1 個], あまり)
			return std::make_pair(tree, p.second);
		}
	}
	
	// k 番目に値を挿入して, ルートを返す
	static node_ptr_type insert(node_ptr_type t, int64_t k, node_ptr_type node) {
		std::pair<node_ptr_type, node_ptr_type> p = split(t, k);
		return merge(merge(p.first, node), p.second);
	}
	
	// k 番目の要素を削除, ルートを返す
	static node_ptr_type erase(node_ptr_type t, int64_t k) {
		std::pair<node_ptr_type, node_ptr_type> right = split(t, k + 1); // [k][1],[n-k-1]
		std::pair<node_ptr_type, node_ptr_type> left = split(right.first, k); // [k][1]
		return merge(left.first, right.second); // [k][n-k-1]
	}
	
	static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == nullptr) return t;
		if constexpr (enable_path_copying) {
			t->left = duplicate_node(t->left);
			t->right = duplicate_node(t->right);
		}
		t->propagate();
		int64_t sz = Node::size(t->left);
		
		if(sz > k) return get(t->left, k);
		else if(sz < k) return get(t->right, k - sz - 1);
		else return t;
	}
	
	inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
};

template <class T>
using randomized_tree = basic_randomized_tree<randomized_tree_node<T>, false>;
template <monoid_concept M>
using foldable_randomized_tree = basic_randomized_tree<foldable_randomized_tree_node<M>, false>;
template <map_monoid_concept MM>
using lazy_randomized_tree = basic_lazy_randomized_tree<lazy_randomized_tree_node<MM>, false>;
template <map_monoid_concept MM>
using reversible_lazy_randomized_tree = basic_lazy_randomized_tree<reversible_randomized_tree_node<MM>, false>;

template <class T>
using persistent_randomized_tree = basic_randomized_tree<randomized_tree_node<T>, true>;
template <monoid_concept M>
using persistent_foldable_randomized_tree = basic_randomized_tree<foldable_randomized_tree_node<M>, true>;
template <map_monoid_concept MM>
using persistent_lazy_randomized_tree = basic_lazy_randomized_tree<lazy_randomized_tree_node<MM>, true>;
template <map_monoid_concept MM>
using persistent_reversible_lazy_randomized_tree = basic_lazy_randomized_tree<reversible_randomized_tree_node<MM>, true>;

} // namespace stk
