#pragma once

#include "stk/math/algebraic_structure_concepts.hpp"
#include "stk/data_structure/binary_tree/internal/storage.hpp"

namespace stk {

template <map_monoid_concept MM, bool Persistent = false, std::int64_t Depth = 30>
class sparse_lazy_segment_tree {
public:
	using data_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
private:
	static_assert(Depth > 0);
	static constexpr auto op = MM::data_monoid::op;
	static constexpr auto composition = MM::lazy_monoid::op;
	static constexpr auto e = MM::data_monoid::e;
	static constexpr auto id = MM::lazy_monoid::e;
	static constexpr auto mapping = MM::mapping;
	static constexpr auto power = MM::power;
	
	struct node;
	using allocator_type = std::conditional_t<Persistent,
		internal::reference_counting_allocator<node>,
		internal::unique_allocator<node>
	>;
	
	using node_ptr_type = allocator_type::ptr_type;
	struct node {
		node_ptr_type left, right;
		data_type data;
		lazy_type lazy;
		bool has_lazy;
		
		node() : left(0), right(0), data(e()), lazy(id()), has_lazy(false) {}
		node(const data_type& x) : left(0), right(0), data(x), lazy(id()), has_lazy(false) {}
		
		void update(const node& left, const node& right) {
			data = op(right.data, left.data);
		}
		
		void map(const lazy_type& f, std::int64_t len) {
			data = MM::mapping(MM::power(f, len), data);
			lazy = MM::lazy_monoid::op(f, lazy);
			has_lazy = true;
		}
		
		void propagate(node& left, node& right, std::int64_t len) {
			if(len != 0) left.map(lazy, len/2);
			if(len != 0) right.map(lazy, len/2);
			lazy = MM::lazy_monoid::e();
			has_lazy = false;
		}
	};
	
	inline static node_ptr_type nil = 0;
	inline static allocator_type pool;
	node_ptr_type root;
	
public:
	sparse_lazy_segment_tree() : root(nil) {}
	
	explicit sparse_lazy_segment_tree(const std::vector<data_type>& vec) : root(nil) {
        root = build(vec, (std::int64_t)vec.size(), 0, 1 << Depth);
    }
    
    sparse_lazy_segment_tree(std::initializer_list<data_type> init) : root(nil) {
        root = build(init.begin(), (std::int64_t)init.size(), 0, 1 << Depth);
    }
private:
	sparse_lazy_segment_tree(node_ptr_type new_root) requires (Persistent) : root(new_root) {}
	
public:
	void apply(std::int64_t l, std::int64_t r, const lazy_type& f) 
	requires (!Persistent) {
		if(l >= r) return;
		root = apply_impl(pool.retain(root), l, r, 0, 1ull << Depth, f);
	}
	
	sparse_lazy_segment_tree apply(std::int64_t l, std::int64_t r, const lazy_type& f) const 
	requires (Persistent) {
		if(l >= r) return sparse_lazy_segment_tree(pool.retain(root));
		auto new_root = apply_impl(pool.retain(root), l, r, 0, 1ull << Depth, f);
		return sparse_lazy_segment_tree(new_root);
	}
	
	data_type prod(std::int64_t l, std::int64_t r) const {
		if(l >= r) return e();
		data_type ans = e();
		prod_impl(root, l, r, 0, 1ull << Depth, ans, id());
		return ans;
	}
	
private:
	void prod_impl(node_ptr_type node, std::int64_t ql, std::int64_t qr, std::int64_t nl, std::int64_t nr, data_type& ans, lazy_type lazy) const {
		if(qr <= nl || nr <= ql) {
			return;
		}
		
		if(ql <= nl && nr <= qr) {
			auto mapped = mapping(power(lazy, nr - nl), pool[node].data);
			ans = op(mapped, ans);
			return;
		}
		
		auto l = pool[node].left;
		auto r = pool[node].right;
		
		lazy = composition(lazy, pool[node].lazy);
		auto nm = (nl + nr) / 2;
		prod_impl(l, ql, qr, nl, nm, ans, lazy);
		prod_impl(r, ql, qr, nm, nr, ans, lazy);
	}

	node_ptr_type apply_impl(node_ptr_type nd, std::int64_t ql, std::int64_t qr, std::int64_t nl, std::int64_t nr, const lazy_type& f) const {
		if(qr <= nl || nr <= ql) return nd;
		
		if(nil == nd) {
			nd = pool.allocate(node());
		}
		
		if(ql <= nl && nr <= qr) {
			nd = pool.writable(nd);
			pool[nd].map(f, nr - nl);
		}
		else {
			nd = prepare(nd, nr - nl);
			
			auto l = pool[nd].left;
			auto r = pool[nd].right;
			
			auto nm = (nl + nr) / 2;
			l = apply_impl(l, ql, qr, nl, nm, f);
			r = apply_impl(r, ql, qr, nm, nr, f);
			pool[nd].left = l;
			pool[nd].right = r;
			pool[nd].update(pool[l], pool[r]);
		}
		
		return nd;
	}
	
	inline static node_ptr_type prepare(node_ptr_type t, std::int64_t len) {
        if(t == nil) return nil;
        
        t = pool.writable(t);
        
		if(pool[t].has_lazy) {
			auto l = pool[t].left;
			auto r = pool[t].right;
			
			if(nil == l) l = pool.allocate(node());
			else l = pool.writable(l);
			if(nil == r) r = pool.allocate(node());
			else r = pool.writable(r);
			
			pool[t].left = l;
			pool[t].right = r;
			
			pool[t].propagate(pool[l], pool[r], len);
		}
        
        return t;
    }
	
	template <typename RandomAccessArray>
	node_ptr_type build(const RandomAccessArray& arr, std::int64_t sz, int64_t nl, int64_t nr) {
		auto new_node = pool.allocate(node());
		if(nl >= sz) return new_node;
		
		if(nr == nl + 1) {
			pool[new_node].data = arr[nl];
			return new_node;
		}
		
		auto nm = (nl + nr) / 2;
		auto l = build(arr, sz, nl, nm);
		auto r = build(arr, sz, nm, nr);
		pool[new_node].left = l;
		pool[new_node].right = r;
		pool[new_node].update(pool[l], pool[r]);
		return new_node;
    }
};

} // namespace stk
