#pragma once

// https://atcoder.jp/contests/code-thanks-festival-2017/tasks/code_thanks_festival_2017_h

#include "stk/data_structure/nary_tree_array.hpp"

#include <vector>
#include <type_traits>
#include <cassert>

namespace stk {

template <bool Persistent = false>
class dsu {
private:
	using container_type = std::conditional_t<Persistent, 
		stk::persistent_nary_tree_array<int, 8>,
		std::vector<int>
	>;
	container_type m_data;
	size_t m_size;
	int m_num_group;
public:
	explicit dsu(size_t N) : m_data(N, -1), m_size(N), m_num_group((int)N) {}
	
	int leader(int u) const requires (Persistent) {
		assert(0 <= u && u < (int)m_size);
		const auto d = m_data[u];
		if(d < 0) return u;
		else return leader(d);
	}
	
	int leader(int u) requires (!Persistent) {
        assert(0 <= u && u < (int)m_data.size());
		if (m_data[u] < 0) return u;
		else return m_data[u] = leader(m_data[u]);
	}
	
	bool same(int u, int v) const requires (Persistent) { return leader(u) == leader(v); }
	bool same(int u, int v) requires (!Persistent) { return leader(u) == leader(v); }
	
	// {新しい PUF, マージできたか}
	// 仮にマージできなくても、新しい UF が返される
	std::pair<dsu, bool> merge(int u, int v) const requires (Persistent) {
		u = leader(u); v = leader(v);
		if(u == v) return std::make_pair(dsu(m_data, size(), num_group()), false);
		
		auto su = m_data[u], sv = m_data[v];
		if(-su < -sv) std::swap(u, v);
		return std::make_pair(
			dsu(
				// サイズを足しこんで親を設定している
				m_data.set(u, su + sv).set(v, u), 
				m_size, 
				m_num_group - 1
			), 
			true
		);
	}
	
	bool merge(int u, int v) requires (!Persistent) {
		u = leader(u); v = leader(v);
		if (u == v) return false;

		if (-m_data[u] < -m_data[v]) std::swap(u, v);
		m_data[u] += m_data[v]; // 上書きされる前にサイズを更新
		m_data[v] = u; // もう子のサイズは使わないので、親を設定

		--m_num_group;

		return true;
	}
	
	size_t size(int u) const { return -m_data[leader(u)]; }
	size_t size() const { return m_size; }
	
	int num_group() const { return m_num_group; }
	
private:
	explicit dsu(container_type&& a, size_t size, int num_group)
	requires (Persistent) : m_data(a), m_size(size), m_num_group(num_group) {}
	
	explicit dsu(const container_type& a, size_t size, int num_group)
	requires (Persistent) : m_data(a), m_size(size), m_num_group(num_group) {}
};

} // namespace stk
