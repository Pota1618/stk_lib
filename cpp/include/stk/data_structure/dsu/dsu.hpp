#pragma once

#include <vector>
#include <functional>
#include <unordered_map>
#include <cassert>

namespace stk {

/*
普通の木構造の UnionFind
経路圧縮とマージテク両方を実装しているので
クエリ O(α(N))
*/
class dsu {
private:
	// size をマイナスで管理することで、配列を使いまわす
	// サイズはリーダーしか参照しないので、そうでない頂点には親を設定する
	std::vector<int> m_data;
	int m_num_group;
public:
	explicit dsu(size_t N) : m_data(N, -1), m_num_group((int)N) {}

	int leader(int u) {
        assert(0 <= u && u < (int)m_data.size());
		if (m_data[u] < 0) return u;
		else return m_data[u] = leader(m_data[u]);
	}

	bool same(int u, int v) { return leader(u) == leader(v); }

	bool merge(int u, int v) {
		u = leader(u); v = leader(v);
		if (u == v) return false;

		if (-m_data[u] < -m_data[v]) std::swap(u, v);
		m_data[u] += m_data[v]; // 上書きされる前にサイズを更新
		m_data[v] = u; // もう子のサイズは使わないので、親を設定

		--m_num_group;

		return true;
	}

	size_t size(int u) { return -m_data[leader(u)]; }
	size_t size() const { return m_data.size(); }

	int num_group() const { return m_num_group; }

	std::vector<std::vector<int>> groups() {
		std::unordered_map<int, int> leader_ids;
		for (int i = 0; i < (int)m_data.size(); ++i) {
			if (leader(i) == i) leader_ids[i] = (int)leader_ids.size();
		}
		std::vector<std::vector<int>> result(leader_ids.size());
		for (int i = 0; i < (int)m_data.size(); ++i) {
			result[leader_ids[leader(i)]].emplace_back(i);
		}
		return result;
	}
};


/*
型と合成方法を与えると勝手にマージしてくれる UnionFind
*/
template<typename Data>
class foldable_dsu : public dsu {
private:
    std::vector<Data> data;
    const function<Data(Data, Data)> op;
public:
    foldable_dsu(const std::vector<Data>& A, const function<Data(Data, Data)>& op)
    	: dsu(A.size()), data(A), op(op) {}
    
    bool merge(int u, int v) override {
        u = leader(u);
        v = leader(v);
        if(u == v) return false;
        
        Data val = op(data[u], data[v]);
        dsu::merge(u, v);
        data[leader(u)] = val;
        
        return true;
    }
    
    Data get(int v) { return data[leader(v)]; }
};


/*
頂点が属する集合の要素を列挙できる UnionFind
木構造ではなく配列をもってマージテクだけしているので
merge はならし O(log N), leader も O(log N)
*/
class enumerable_dsu {
private:
    int m_num_groups;
    std::vector<std::vector<int>> A;
public:
    enumerable_dsu(size_t N) : m_num_groups((int)N), A(N, std::vector<int>(1)) {
        for(size_t i = 0; i < N; ++i) A[i][0] = i;
    }
    
    int leader(int v) {
        assert(0 <= v && v < (int)A.size());
        if(A[v].front() == v) return v;
        // マージする前に経路圧縮すると配列が変わってしまうのでしてない
        return leader(A[v].front());
    }
    
    bool same(int u, int v) {
        return leader(u) == leader(v);
    }
    
    bool merge(int u, int v) {
        u = leader(u); v = leader(v);
        if(u == v) return false;
        
        if(A[u].size() < A[v].size()) std::swap(u, v);
        
        // A[u] の後ろに A[v] を追加
        A[u].insert(A[u].end(), A[v].begin(), A[v].end());
        
        A[v].clear();
        A[v].emplace_back(u);
        
        --m_num_groups;
        return true;
    }
    
    std::vector<int> group(int v) {
        return A[leader(v)];
    }
    size_t size() const {
        return A.size();
    }
    size_t size(int v) {
        return A[leader(v)].size();
    }
};

}
