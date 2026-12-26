#include "stk/data_structure/binary_tree/binary_tree_array.hpp"

#include <iostream>

int main() {
	using pvector = stk::tree_vector<int, true>;
	std::vector<pvector> A(1);
	
	int Q; std::cin >> Q;
	while(Q--) {
		int q; std::cin >> q;
		if(q == 0) {
			int t, x; std::cin >> t >> x;
			++t;
			A.emplace_back(A[t].insert(A[t].size(), x));
		}
		else {
			int t; std::cin >> t;
			++t;
			int ans = A[t].get(0);
			A.emplace_back(A[t].erase(0));
			std::cout << ans << '\n';
		}
	}
}
