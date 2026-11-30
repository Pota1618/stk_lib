#include "stk/DataStructure/BinaryTree/RBST.hpp"

#include "stk/Math/ModInt.hpp"
using mint = ModInt998244353;

#include <iostream>
#include <vector>
#include <cassert>
using namespace std;

void PersistentRBSTArrayTest(int N) {
	using RBSTArray = PersistentRBSTArray<RangeAffineRangeSum<mint>>;
	vector<RBSTArray> A(1);
	vector<vector<mint>> B(1);
	
	for(int i = 0; i < N; ++i) {
		int val = rand() % 998244353;
		B.back().emplace_back(val);
		A[0] = A[0].insert(i, val);
	}
	
	vector<string> command_vec = {
		"get",
		"reverse",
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
		else val = rand() % mx;
	};
	const auto InputRange = [&](int& l, int& r, int mx) {
		InputInt(l, mx + 1);
		InputInt(r, mx + 1);
		if(l > r) swap(l, r);
	};
	const auto InputCommand = [&](string& cmd) {
		if constexpr (INPUT_FROM_FILE) cin >> cmd;
		else cmd = command_vec[rand() % command_vec.size()];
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
		else if(command == "reverse") {
			int l, r;
			InputRange(l, r, sz);
			
			A.emplace_back(arr.reverse(l, r));
			
			reverse(brr.begin() + l, brr.begin() + r);
			B.emplace_back(brr);
		}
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
		// PrintAll();
		
		Validate2(target, (int)B.size() - 1);
		
	}
	Validate();
	cout << endl;
}

void BinarySearchTreeTest() {
	PersistentRBSTArrayTest(0);
	PersistentRBSTArrayTest(100);
}
