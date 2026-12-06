#include "stk/data_structure/binary_tree/array/binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/array/lazy_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/array/persistent_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/array/persistent_lazy_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/common/RandomGenerator.hpp"
#include "stk/Math/ModInt.hpp"
#include "stk/Math/AlgebraicStructures.hpp"

#include <iostream>
#include <cassert>

namespace {
using namespace std;

template <typename T>
concept HasProd = requires(T t) { t.prod(declval<int64_t>(), declval<int64_t>()); };
template <typename T>
concept HasReverse = requires(T t) { t.reverse(declval<int64_t>(), declval<int64_t>()); };

void RBSTArrayTest(const int N, const uint64_t seed) {
	printf("Begin : RBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using u64 = unsigned long long;
	using Array = stk::binary_tree_array<stk::randomized_binary_search_tree<u64>>;
	Array A;
	
	static_assert(!HasProd<Array>);
	static_assert(stk::binary_tree_node_concept<Array::node_type>);
	
	vector<u64> B;
	for(int i = 0; i < N; ++i) {
		u64 a = rng();
		A.insert(i, a);
		B.emplace_back(a);
	}
	
	const auto Check = [&]() -> bool {
		if(A.size() != (int64_t)B.size()) return false;
		for(int i = 0; i < A.size(); ++i) {
			if(A.get(i) != B[i]) return false;
		}
		return true;
	};
	
	for(int qi = 0; qi < 1000; ++qi) {
		u64 q = rng() % 3;
		if(q == 0 && A.size() > 1) {
			u64 k = rng() % A.size();
			assert(A.get(k) == B[k]);
		}
		else if(q == 1) {
			u64 k = rng.u64_less_than(A.size() + 1);
			u64 v = rng();
			A.insert(k, v);
			B.insert(B.begin() + k, v);
		}
		else if(q == 2 && A.size()) {
			u64 k = rng.u64_less_than(A.size());
			A.erase(k);
			B.erase(B.begin() + k);
		}
		assert(Check());
	}
	printf("End : RBSTArrayTest\n");
}

void FoldableRBSTArrayTest(const int N, const uint64_t seed) {
	printf("Begin : FoldableRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using mint = ModInt998244353;
	using M = AffineMonoid<mint>;
	using Array = stk::binary_tree_array<stk::foldable_binary_search_tree<M>>;
	
	static_assert(stk::binary_tree_node_concept<Array::node_type>);
	static_assert(HasProd<Array>);
	
	vector<M::value_type> B;
	for(int i = 0; i < N; ++i) {
		mint a(rng());
		mint b(rng());
		B.emplace_back(a, b);
	}
	Array A(B);
	
	const auto Check = [&]() -> bool {
		if(A.size() != (int64_t)B.size()) return false;
		for(int i = 0; i < A.size(); ++i) {
			if(A.get(i) != B[i]) return false;
		}
		return true;
	};
	
	for(int qi = 0; qi < 1000; ++qi) {
		int q = rng() % 3;
		if(q == 0 && A.size() > 1) { // get
			auto k = rng() % A.size();
			assert(A.get(k) == B[k]);
		}
		else if(q == 1) { // insert
			int k = (int)rng.u64_less_than(A.size() + 1);
			mint v(rng());
			mint w(rng());
			A.insert(k, {v, w});
			B.insert(B.begin() + k, {v, w});
		}
		else if(q == 2 && A.size()) { // erase
			auto k = rng.u64_less_than(A.size());
			A.erase(k);
			B.erase(B.begin() + k);
		}
		else if(q == 3) { // prod
			auto [l, r] = rng.u64_range(A.size());
			auto res_b = M::e();
			for(auto i = l; i < r; ++i) res_b = M::op(B[i], res_b);
			assert(A.prod(l, r) == res_b);
		}
		assert(Check());
	}
	printf("End : FoldableRBSTArrayTest\n");
}

void PersistentRBSTArrayTest(const int N, const uint64_t seed) {
	printf("Begin : PersistentRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using u64 = uint64_t;
	using Array = stk::persistent_binary_tree_array<stk::persistent_randomized_binary_search_tree<u64>>;
	
	static_assert(!HasProd<Array>);
	static_assert(stk::persistent_binary_tree_node_concept<Array::node_type>);
	
	vector<Array> A(1);
	vector<vector<u64>> B(1);
	
	for(int i = 0; i < N; ++i) {
		auto x = rng();
		A[0] = A[0].insert(i, x);
		B[0].emplace_back(x);
	}
	
	for(int qi = 0; qi < 1000; ++qi) {
		auto q = rng() % 5;
		auto k = rng.u64_less_than(B.size());
		const auto& arr = A[k];
		auto brr = B[k];
		
		if(q == 0) { // insert
			auto idx = rng.u64_less_than(brr.size() + 1);
			auto val = rng();
			A.emplace_back(arr.insert(idx, val));
			brr.insert(brr.begin() + idx, val);
			B.emplace_back(brr);
		}
		else if(q == 1) { // erase
			if(brr.size() == 0) continue;
			auto idx = rng.u64_less_than(brr.size());
			A.emplace_back(arr.erase(idx));
			brr.erase(brr.begin() + idx);
			B.emplace_back(brr);
		}
		else if(q == 2) { // merge
			auto idx = rng.u64_less_than(B.size());
			A.emplace_back(arr.merge(A[idx]));
			copy(B[idx].begin(), B[idx].end(), back_inserter(brr));
			B.emplace_back(brr);
		}
		else if(q == 3) { // split
			if(brr.size() == 0) continue;
			auto idx = rng.u64_less_than(brr.size());
			auto [al, ar] = arr.split(idx);
			A.emplace_back(al);
			A.emplace_back(ar);
			B.emplace_back(brr.begin(), brr.begin() + idx);
			B.emplace_back(brr.begin() + idx, brr.end());
		}
		else if(q == 4) { // set
			if(brr.size() == 0) continue;
			auto idx = rng.u64_less_than(brr.size());
			auto val = rng();
			A.emplace_back(arr.set(idx, val));
			brr[idx] = val;
			B.emplace_back(brr);
		}
		
		assert(A.back().size() == (int64_t)B.back().size());
		
		// random check
		for(int i = 0; i < 100; ++i) {
			auto random_idx = rng.u64_less_than(B.size());
			const auto& rand_a = A[random_idx];
			const auto& rand_b = B[random_idx];
			assert(rand_a.size() == (int64_t)rand_b.size());
			if(rand_b.size() == 0) continue;
			auto idx = rng.u64_less_than(rand_b.size());
			assert(rand_b[idx] == rand_a.get(idx));
		}
	}
	// check all
	for(int i = 0; i < (int)B.size(); ++i) {
		assert((int64_t)B[i].size() == A[i].size());
		vector<u64> a;
		for(auto x : A[i]) a.emplace_back(x);
		assert(a == B[i]);
	}
	printf("End : PersistentRBSTArrayTest\n");
}

void PersistentFoldableRBSTArrayTest(const int N, const uint64_t seed) {
	printf("Begin : PersistentFoldableRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using mint = ModInt998244353;
	using M = AffineMonoid<mint>;
	using Tree = stk::persistent_foldable_randomized_binary_search_tree<M>;
	using Array = stk::persistent_binary_tree_array<Tree>;
	
	static_assert(stk::foldable_binary_tree_concept<Tree>);
	static_assert(HasProd<Array>);
	static_assert(stk::PersistentFoldableBinaryTreeNodeConcept<Array::node_type>);
	
	vector<Array> A(1);
	vector<vector<M::value_type>> B(1);
	
	for(int i = 0; i < N; ++i) {
		mint x(rng());
		mint y(rng());
		A[0] = A[0].insert(i, {x, y});
		B[0].emplace_back(x, y);
	}
	
	for(int qi = 0; qi < 1000; ++qi) {
		auto q = rng() % 5;
		auto k = rng.u64_less_than(B.size());
		const auto& arr = A[k];
		auto brr = B[k];
		
		if(q == 0) { // prod
			auto [l, r] = rng.u64_range(brr.size());
			auto res_a = arr.prod(l, r);
			auto res_b = M::e();
			for(auto i = l; i < r; ++i) res_b = M::op(brr[i], res_b);
			assert(res_a == res_b);
		}
		if(q == 1) { // insert
			auto idx = rng.u64_less_than(brr.size() + 1);
			mint x(rng());
			mint y(rng());
			A.emplace_back(arr.insert(idx, {x, y}));
			brr.insert(brr.begin() + idx, {x, y});
			B.emplace_back(brr);
		}
		else if(q == 2) { // erase
			if(brr.size() == 0) continue;
			auto idx = rng.u64_less_than(brr.size());
			A.emplace_back(arr.erase(idx));
			brr.erase(brr.begin() + idx);
			B.emplace_back(brr);
		}
		else if(q == 3) { // merge
			auto idx = rng.u64_less_than(B.size());
			A.emplace_back(arr.merge(A[idx]));
			copy(B[idx].begin(), B[idx].end(), back_inserter(brr));
			B.emplace_back(brr);
		}
		else if(q == 4) { // split
			if(brr.size() == 0) continue;
			auto idx = rng.u64_less_than(brr.size());
			auto [al, ar] = arr.split(idx);
			A.emplace_back(al);
			A.emplace_back(ar);
			B.emplace_back(brr.begin(), brr.begin() + idx);
			B.emplace_back(brr.begin() + idx, brr.end());
		}
		
		assert(A.back().size() == (int64_t)B.back().size());
		
		// random check
		for(int i = 0; i < 100; ++i) {
			auto random_idx = rng.u64_less_than(B.size());
			const auto& rand_a = A[random_idx];
			const auto& rand_b = B[random_idx];
			assert(rand_a.size() == (int64_t)rand_b.size());
			if(rand_b.size() == 0) continue;
			auto idx = rng.u64_less_than(rand_b.size());
			assert(rand_b[idx] == rand_a.get(idx));
		}
		
		for(int i = 0; i < (int)B.size(); i += 100) {
			assert((int64_t)B[i].size() == A[i].size());
			vector<M::value_type> a;
			for(auto x : A[i]) a.emplace_back(x);
			assert(a == B[i]);
		}
	}
	// check all
	for(int i = 0; i < (int)B.size(); ++i) {
		assert((int64_t)B[i].size() == A[i].size());
		vector<M::value_type> a;
		for(auto x : A[i]) a.emplace_back(x);
		assert(a == B[i]);
	}
	printf("End : PersistentFoldableRBSTArrayTest\n");
}

void LazyRBSTArrayTest(int N, uint64_t seed) {
	printf("Begin : LazyRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using mint = ModInt998244353;
	using MM = RangeAffineRangeSum<mint>;
	using Array = stk::lazy_binary_tree_array<stk::lazy_binary_search_tree<MM>>;
	
	static_assert(!HasReverse<Array>);
	static_assert(stk::lazy_binary_tree_node_concept<Array::node_type>);
	
	Array A;
	vector<mint> B;
	
	for(int i = 0; i < N; ++i) {
		auto a = rng.u64_less_than(mint::mod());
		A.insert(i, a);
		B.emplace_back(a);
	}
	
	for(int qi = 0; qi < 1000; ++qi) {
		auto q = rng.u64_less_than(5);
		if(q == 0) { // get
			if(B.size() == 0) continue;
			auto k = rng.u64_less_than(B.size());
			assert(A.get(k).val() == B.at(k).val());
		}
		// else if(q == 1) { // reverse
		// 	auto [l, r] = rng.u64_range(B.size());
		// 	A.reverse(l, r);
		// 	reverse(B.begin() + l, B.begin() + r);
		// }
		else if(q == 2) { // apply
			auto [l, r] = rng.u64_range(B.size());
			auto a = rng.u64_less_than(mint::mod());
			auto b = rng.u64_less_than(mint::mod());
			A.apply(l, r, {a, b});
			for(auto i = l; i < r; ++i) B[i] = a * B[i] + b;
		}
		else if(q == 3) { // prod
			auto [l, r] = rng.u64_range(B.size());
			auto res_a = A.prod(l, r);
			auto res_b = mint::raw(0);
			for(auto i = l; i < r; ++i) res_b += B[i];
			assert(res_a.val() == res_b.val());
		}
		else if(q == 4) { // insert
			auto k = rng.u64_less_than(B.size() + 1);
			mint v(rng());
			A.insert(k, v);
			B.insert(B.begin() + k, v);
		}
		else if(q == 1) { //erase
			if(B.size() == 0) continue;
			auto k = rng.u64_less_than(B.size());
			A.erase(k);
			B.erase(B.begin() + k);
		}
		// check
		assert(A.size() == (int64_t)B.size());
		for(int i = 0; i < A.size(); ++i) {
			assert(A.get(i).val() == B.at(i).val());
		}
	}
	printf("End : LazyRBSTArrayTest\n");
}

void ReversibleLazyRBSTArrayTest(int N, uint64_t seed) {
	printf("Begin : ReversibleRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using mint = ModInt998244353;
	using MM = RangeSetRangeComposite<mint>;
	using RBSTArray = stk::lazy_binary_tree_array<stk::reversible_lazy_binary_search_tree<MM>>;
	
	static_assert(stk::ReversibleLazyBinaryTreeNodeConcept<RBSTArray::node_type>);
	
	RBSTArray A;
	vector<MM::data_monoid::value_type> B;
	
	for(int i = 0; i < N; ++i) {
		auto x = rng.u64_less_than(mint::mod());
		auto y = rng.u64_less_than(mint::mod());
		A.insert(i, {x, y});
		B.emplace_back(x, y);
	}
	
	for(int qi = 0; qi < 1000; ++qi) {
		auto q = rng.u64_less_than(6);
		if(q == 0) { // get
			if(B.size() == 0) continue;
			auto k = rng.u64_less_than(B.size());
			assert(A.get(k) == B.at(k));
		}
		else if(q == 1) { // reverse
			auto [l, r] = rng.u64_range(B.size());
			A.reverse(l, r);
			reverse(B.begin() + l, B.begin() + r);
		}
		else if(q == 2) { // apply
			auto [l, r] = rng.u64_range(B.size());
			auto a = rng.u64_less_than(mint::mod());
			auto b = rng.u64_less_than(mint::mod());
			A.apply(l, r, {a, b});
			for(auto i = l; i < r; ++i) B[i] = {a, b};
		}
		else if(q == 3) { // prod
			auto [l, r] = rng.u64_range(B.size());
			auto res_a = A.prod(l, r);
			auto res_b = MM::data_monoid::e();
			for(auto i = l; i < r; ++i) res_b = MM::data_monoid::op(B[i], res_b);
			assert(res_a == res_b);
		}
		else if(q == 4) { // insert
			auto k = rng.u64_less_than(B.size() + 1);
			mint v(rng());
			mint w(rng());
			A.insert(k, {v, w});
			B.insert(B.begin() + k, {v, w});
		}
		else if(q == 5) { //erase
			if(B.size() == 0) continue;
			auto k = rng.u64_less_than(B.size());
			A.erase(k);
			B.erase(B.begin() + k);
		}
		// check
		assert(A.size() == (int64_t)B.size());
		for(int i = 0; i < A.size(); ++i) {
			assert(A.get(i) == B.at(i));
		}
	}
	printf("End : ReversibleRBSTArrayTest\n");
}

void PersistentLazyRBSTArrayTest(int N, uint64_t seed) {
	printf("Begin : PersistentLazyRBSTArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	using mint = ModInt998244353;
	RandomNumberGenerator rng(seed);
	using MM = RangeAffineRangeSum<mint>;
	using RBSTArray = stk::persistent_lazy_binary_tree_array<stk::persistent_lazy_randomized_binary_search_tree<MM>>;
	
	static_assert(stk::persistent_lazy_binary_tree_node_concept<RBSTArray::node_type>);
	static_assert(!HasReverse<RBSTArray>);
	
	vector<RBSTArray> A(1);
	vector<vector<mint>> B(1);
	
	for(int i = 0; i < N; ++i) {
		int val = rng() % mint::mod();
		B.back().emplace_back(val);
		A[0] = A[0].insert(i, val);
	}
	
	vector<string> command_vec = {
		"get",
		// "reverse",
		"apply",
		"prod",
		"insert",
		"erase",
		"duplicate",
		"split",
		"merge",
		"copy"
	};
	
	constexpr bool INPUT_FROM_FILE = false;
	const auto InputInt = [&](int& val, int mx) { 
		if constexpr (INPUT_FROM_FILE) cin >> val;
		else val = rng() % mx;
	};
	const auto InputRange = [&](int& l, int& r, int mx) {
		InputInt(l, mx + 1);
		InputInt(r, mx + 1);
		if(l > r) swap(l, r);
	};
	const auto InputCommand = [&](string& cmd) {
		if constexpr (INPUT_FROM_FILE) cin >> cmd;
		else cmd = command_vec[rng() % command_vec.size()];
	};
	
	const auto ProcessCommand = [&](const int arr_id, const string& command) {
		const auto& arr = A[arr_id];
		vector<mint> brr = B[arr_id];
		const int sz = (int)brr.size();
		
		if(command == "get") {
			if(sz == 0) return;
			int k;
			InputInt(k, sz);
			
			assert(arr.get(k).val() == brr.at(k).val());
		}
		// else if(command == "reverse") {
		// 	int l, r;
		// 	InputRange(l, r, sz);
			
		// 	A.emplace_back(arr.reverse(l, r));
			
		// 	reverse(brr.begin() + l, brr.begin() + r);
		// 	B.emplace_back(brr);
		// }
		else if(command == "apply") {
			int l, r, a, b;
			InputRange(l, r, sz);
			InputInt(a, (int)mint::mod());
			InputInt(b, (int)mint::mod());
			
			A.emplace_back(arr.apply(l, r, {mint(a), mint(b)}));
			
			for(int i = l; i < r; ++i) brr[i] = brr[i] * a + b;
			B.emplace_back(brr);
		}
		else if(command == "prod") {
			int l, r; 
			InputRange(l, r, sz);
			
			mint ans = 0;
			for(int i = l; i < r; ++i) ans += brr[i];
			assert(ans.val() == arr.prod(l, r).val());
		}
		else if(command == "insert") {
			int k, x;
			InputInt(k, sz + 1);
			InputInt(x, (int)mint::mod());
			
			A.emplace_back(arr.insert(k, mint(x)));
			
			brr.insert(brr.begin() + k, mint(x));
			B.emplace_back(brr);
		}
		else if(command == "erase") {
			if(brr.size() == 0) return;
			int k;
			InputInt(k, sz);
			
			A.emplace_back(arr.erase(k));
			
			brr.erase(brr.begin() + k);
			B.emplace_back(brr);
		}
		else if(command == "duplicate") {
			A.emplace_back(arr.duplicate());
			B.emplace_back(brr);
		}
		else if(command == "split") {
			if(rand() % 2 != 0) return;
			int k;
			InputInt(k, sz + 1);
			
			auto [x, y] = arr.split(k);
			A.emplace_back(x);
			A.emplace_back(y);
			
			B.emplace_back(brr.begin(), brr.begin() + k);
			B.emplace_back(brr.begin() + k, brr.end());
		}
		else if(command == "merge") {
			int k;
			InputInt(k, B.size());
			
			A.emplace_back(arr.merge(A[k]));
			
			copy(B[k].begin(), B[k].end(), back_inserter(brr));
			B.emplace_back(brr);
		}
		else if(command == "copy") {
			int dst_l, src_id, src_l, len;
			InputInt(dst_l, sz + 1);
			InputInt(src_id, (int)B.size());
			InputInt(src_l, (int)B[src_id].size() + 1);
			InputInt(len, min((int)brr.size() - dst_l, (int)B[src_id].size() - src_l) + 1);
			
			A.emplace_back(arr.copy(A[src_id], src_l, dst_l, len));
			
			for(int i = 0; i < len; ++i) {
				brr[dst_l + i] = B[src_id][src_l + i];
			}
			B.emplace_back(brr);
		}
		else {
			cout << "INVALID_COMMAND\n";
			return;
		}
	};
	/*
	const auto PrintAll = [&]() {
		for(int i = 0; i < (int)A.size(); ++i) {
			cout << i << "\t";
			for(auto x : A[i]) cout << x.val() << "\t";
			cout << endl;
		}
	};
	*/
	const auto Validate = [&]() {
		assert(A.size() == B.size());
		int mx_sz = -1;
		for(int i = 0; i < (int)A.size(); ++i) {
			assert(A[i].size() == (int64_t)B[i].size());
			mx_sz = max(mx_sz, (int)B[i].size());
		}
		
		cout << "# of Querries = " << (int)B.size() - 1 << endl;
		cout << "Max Array Size = " << mx_sz << endl;
		
		for(int i = 0; i < (int)A.size(); ++i) {
			vector<mint> arr;
			for(auto x : A[i]) arr.emplace_back(x);
			for(int j = 0; j < (int)arr.size(); ++j) {
				assert(arr[j].val() == B[i][j].val());
			}
		}
		cout << "Validated\n";
	};
	const auto Validate2 = [&](int x, int y) {
		for(int i = 0; i < (int)B[x].size(); ++i) {
			assert(A[x].get(i).val() == B[x][i].val());
		}
		for(int i = 0; i < (int)B[y].size(); ++i) {
			assert(A[y].get(i).val() == B[y][i].val());
		}
	};
	
	for(int qi = 0; qi < 1000; ++qi) {
		string command; InputCommand(command);
		if(command == "exit") { break; }
		int target; InputInt(target, (int)B.size());
		if(target < 0 || target >= (int)B.size()) {
			cout << "Invalid Target\n";
			continue;
		}
		ProcessCommand(target, command);
		Validate2(target, (int)B.size() - 1);
	}
	Validate();
	printf("End : PersistentLazyRBSTArrayTest\n");
}

void PersistentReversibleLazyRBSTArrayTest(int N, uint64_t seed) {
	printf("Begin : PersistentReversibleLazyBinaryTreeArrayTest\n");
	printf("seed = %llu, N = %d\n", seed, N);
	
	RandomNumberGenerator rng(seed);
	using mint = ModInt998244353;
	using MM = RangeSetRangeComposite<mint>;
	using Tree = stk::persistent_reversible_lazy_randomized_binary_search_tree<MM>;
	using RBSTArray = stk::persistent_lazy_binary_tree_array<Tree>;
	
	static_assert(stk::PersistentReversibleLazyBinaryTreeNodeConcept<RBSTArray::node_type>);
	
	vector<RBSTArray> A;
	vector<vector<MM::data_monoid::value_type>> B(1);
	
	for(int i = 0; i < N; ++i) {
		auto x = rng.u64_less_than(mint::mod());
		auto y = rng.u64_less_than(mint::mod());
		B[0].emplace_back(x, y);
	}
	A.emplace_back(B[0]);
	
	const auto Check = [&](int idx) {
		assert(A[idx].size() == (int64_t)B[idx].size());
		vector<MM::data_monoid::value_type> C;
		for(auto x : A[idx]) C.emplace_back(x);
		assert(C == B[idx]);
	};
	
	for(int qi = 0; qi < 1000; ++qi) {
		auto q = rng.u64_less_than(6);
		auto k = rng.u64_less_than(B.size());
		const auto& arr = A[k];
		vector<MM::data_monoid::value_type> brr = B.at(k);
		if(q == 0) { // get
			if(brr.size() == 0) continue;
			auto i = rng.u64_less_than(brr.size());
			auto res_a = arr.get(i);
			auto res_b = brr.at(i);
			assert(res_a == res_b);
		}
		else if(q == 1) { // reverse
			auto [l, r] = rng.u64_range(brr.size());
			A.emplace_back(arr.reverse(l, r));
			reverse(brr.begin() + l, brr.begin() + r);
			B.emplace_back(brr);
		}
		else if(q == 2) { // apply
			auto [l, r] = rng.u64_range(brr.size());
			auto a = rng.u64_less_than(mint::mod());
			auto b = rng.u64_less_than(mint::mod());
			A.emplace_back(arr.apply(l, r, {a, b}));
			for(auto i = l; i < r; ++i) brr[i] = {a, b};
			B.emplace_back(brr);
		}
		else if(q == 3) { // prod
			auto [l, r] = rng.u64_range(brr.size());
			auto res_a = arr.prod(l, r);
			auto res_b = MM::data_monoid::e();
			for(auto i = l; i < r; ++i) res_b = MM::data_monoid::op(brr[i], res_b);
			assert(res_a == res_b);
		}
		else if(q == 4) { // insert
			auto i = rng.u64_less_than(brr.size() + 1);
			mint v(rng());
			mint w(rng());
			A.emplace_back(arr.insert(i, {v, w}));
			brr.insert(brr.begin() + i, {v, w});
			B.emplace_back(brr);
		}
		else if(q == 5) { //erase
			if(brr.size() == 0) continue;
			auto i = rng.u64_less_than(brr.size());
			A.emplace_back(arr.erase(i));
			brr.erase(brr.begin() + i);
			B.emplace_back(brr);
		}
		
		Check(k);
		Check((int64_t)B.size() - 1);
	}
	printf("Pass all queries\n");
	for(int i = 0; i < (int)B.size(); ++i) {
		Check(i);
	}
	
	printf("End : PersistentReversibleLazyBinaryTreeArrayTest\n");
}

void RunRBSTArrayTest() {
	RBSTArrayTest(0, 0);
	RBSTArrayTest(1000, 1);
	RBSTArrayTest(1000, 2);
}

void RunFoldableRBSTArrayTest() {
	FoldableRBSTArrayTest(0, 100);
	FoldableRBSTArrayTest(1000, 101);
	FoldableRBSTArrayTest(1000, 102);
}

void RunPersistentRBSTArrayTest() {
	PersistentRBSTArrayTest(0, 10);
	PersistentRBSTArrayTest(200, 11);
	PersistentRBSTArrayTest(800, 12);
}

void RunPersistentFoldableRBSTArrayTest() {
	PersistentFoldableRBSTArrayTest(0, 15);
	PersistentFoldableRBSTArrayTest(10, 15);
	PersistentFoldableRBSTArrayTest(200, 16);
	PersistentFoldableRBSTArrayTest(800, 17);
}

void RunLazyRBSTArrayTest() {
	LazyRBSTArrayTest(0, 20);
	LazyRBSTArrayTest(500, 21);
	LazyRBSTArrayTest(1000, 22);
}

void RunReversibleLazyRBSTArrayTest() {
	ReversibleLazyRBSTArrayTest(0, 30);
	ReversibleLazyRBSTArrayTest(500, 31);
	ReversibleLazyRBSTArrayTest(1000, 32);
}

void RunPersistentLazyRBSTArrayTest() {
	PersistentLazyRBSTArrayTest(0, 40);
	PersistentLazyRBSTArrayTest(100, 42);
	PersistentLazyRBSTArrayTest(200, 43);
}

void RunPersistentReversibleLazyRBSTArrayTest() {
	PersistentReversibleLazyRBSTArrayTest(0, 50);
	PersistentReversibleLazyRBSTArrayTest(100, 52);
	PersistentReversibleLazyRBSTArrayTest(200, 53);
}

void RunAllTests() {
	RunRBSTArrayTest();
	RunFoldableRBSTArrayTest();
	RunReversibleLazyRBSTArrayTest();
	RunPersistentRBSTArrayTest();
	RunPersistentFoldableRBSTArrayTest();
	RunLazyRBSTArrayTest();
	RunPersistentLazyRBSTArrayTest();
	RunPersistentReversibleLazyRBSTArrayTest();
}

} // namespace;
