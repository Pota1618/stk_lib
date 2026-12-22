#pragma once

#include <utility>
#include <memory>
#include <cstdint>

#include "randomized_tree_nodes.hpp"
#include "../internal/storage.hpp"
#include "../internal/binary_tree_concepts.hpp"

namespace stk {

template <binary_tree_node_concept Node, class Allocator>
class basic_randomized_tree {
public:
	using node_type = Node;
	using node_ptr_type = node_type::node_ptr_type;
	using allocator_type = Allocator;
	inline static allocator_type pool;
	inline static constexpr node_ptr_type nil = 0;
public:
	static uint64_t xor_shift() {
		static uint64_t x = 123456789, y = 362436069, z = 521288629, w = 88675123;
		uint64_t t = (x ^ (x << 11)); x = y; y = z; z = w;
		return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
	}
	
	static node_ptr_type merge(node_ptr_type l, node_ptr_type r) {
		if(l == nil) return r;
		if(r == nil) return l;
		
		if(xor_shift() % (uint64_t)(pool[l].size() + pool[r].size()) < (uint64_t)pool[l].size()) {
			prepare<false, true>(l);
			pool[l].right = merge(pool[l].right, r);
			update(l);
			return l;
		}
		else {
			prepare<true, false>(r);
			pool[r].left = merge(l, pool[r].left);
			update(r);
			return r;
		}
	}
	
	// split tree into [k elements] and [(size(tree) - k) elements]
	static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type tree, int64_t k) {
		if(tree == nil) return std::make_pair(nil, nil);
		if(k <= pool[pool[tree].left].size()) {
			// 左のノードからから k 個切り離す
			prepare<true, false>(tree);
			auto p = split(pool[tree].left, k);
			// あまりを元の木につなげなおす
			pool[tree].left = p.second;
			// つなぎなおされたノードをアップデート
			update(tree);
			// (切り離した k 個, あまりをつなぎなおした元の木)
			return std::make_pair(p.first, tree);
		}
		else {
			// left 側の個数 + t (一個)だけでは足りないため、right から k-left.size 個必要
			// 右側のノードから k - left.size - 1 個切り離す
			// -1 は、t を最後にプラスするため
			prepare<false, true>(tree);
			auto p = split(pool[tree].right, k - pool[pool[tree].left].size() - 1);
			// t.left 側を全部使うので、right に切り離した分をつなげる
			pool[tree].right = p.first;
			// つなぎなおされたノードをアップデート
			update(tree);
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
        if(t == nil) return nil;
        prepare<false, false>(t);
		int64_t sz = pool[pool[t].left].size();
		
		if(sz > k) return get(pool[t].left, k);
		else if(sz < k) return get(pool[t].right, k - sz - 1);
		else return t;
	}
	
	inline static void update(node_ptr_type node) {
        pool[node].update(pool[pool[node].left], pool[pool[node].right]);
    }
	
	// t の子を書き込み可能にする (lazy の消化とコピー)
    // join, split, split_last の最初で呼ばれる
    template <bool L, bool R>
    inline static void prepare(node_ptr_type t) {
        if constexpr (lazy_binary_tree_node_concept<node_type>) {
            auto l = pool.writable(pool[t].left);
            auto r = pool.writable(pool[t].right);

            pool[t].left = l;
            pool[t].right = r;
            
            pool[t].propagate(pool[l], pool[r]);
        }
        else {
            if constexpr (L)
                pool[t].left = pool.writable(pool[t].left);

            if constexpr (R)
                pool[t].right = pool.writable(pool[t].right);
        }
    }
};

#include "../internal/default_binary_tree.hpp"

template <class T>
using randomized_tree = basic_randomized_tree<
	randomized_tree_node<T>,
	internal::unique_allocator<randomized_tree_node<T>>
>;

template <monoid_concept M>
using foldable_randomized_tree = basic_randomized_tree<
	foldable_randomized_tree_node<M>,
	internal::unique_allocator<foldable_randomized_tree_node<M>>
>;

template <map_monoid_concept MM>
using lazy_randomized_tree = basic_randomized_tree<
	lazy_randomized_tree_node<MM>,
	internal::unique_allocator<lazy_randomized_tree_node<MM>>
>;

template <map_monoid_concept MM>
using reversible_lazy_randomized_tree = basic_randomized_tree<
	reversible_lazy_randomized_tree_node<MM>,
	internal::unique_allocator<reversible_lazy_randomized_tree_node<MM>>
>;

template <class T>
using persistent_randomized_tree = basic_randomized_tree<
	randomized_tree_node<T>,
	internal::reference_counting_allocator<randomized_tree_node<T>>
>;

template <monoid_concept M>
using persistent_foldable_randomized_tree = basic_randomized_tree<
	foldable_randomized_tree_node<M>,
	internal::reference_counting_allocator<foldable_randomized_tree_node<M>>
>;

template <map_monoid_concept MM>
using persistent_lazy_randomized_tree = basic_randomized_tree<
	lazy_randomized_tree_node<MM>,
	internal::reference_counting_allocator<lazy_randomized_tree_node<MM>>
>;

template <map_monoid_concept MM>
using persistent_reversible_lazy_randomized_tree = basic_randomized_tree<
	reversible_lazy_randomized_tree_node<MM>,
	internal::reference_counting_allocator<reversible_lazy_randomized_tree_node<MM>>
>;

} // namespace stk
