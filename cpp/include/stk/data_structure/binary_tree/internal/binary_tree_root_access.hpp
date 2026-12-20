#pragma once

namespace stk::internal {

/*
データ構造のルートにアクセスするための共用の構造体。
アクセスしたいクラスはこれを継承する。
アクセスされるデータ構造はこれを
friend class internal::binary_tree_root_access;
とする。

他にアクセスしたい要素が増えた場合もここに追加すればよい。
*/
struct binary_tree_root_access {
protected:
	template <class DataStructure>
	inline static auto get_root(const DataStructure& s) {
		return s.root;
	}
	template <class DataStructure>
	inline static void set_root(DataStructure& s, DataStructure::node_ptr_type new_root) {
		s.root = new_root;
	}
	template <class DataStructure>
	inline static auto& get_pool(const DataStructure& s) {
		return s.pool;
	}
};

} // namespace stk::internal
