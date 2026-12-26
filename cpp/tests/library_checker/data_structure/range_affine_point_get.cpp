#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/math/algebraic_structures.hpp"
#include "stk/math/modint.hpp"

#include  <iostream>

int main() {
	using mint = stk::modint998244353;
	using M = stk::range_affine_range_sum<mint>;
	
	int N, Q; std::cin >> N >> Q;
	std::vector<mint> tmp;
	tmp.reserve(N);
	for(int i = 0; i < N; ++i) {
		int a; std::cin >> a;
		tmp.emplace_back(a);
	}
	
	stk::lazy_tree_vector<M> A(tmp);
	
	while(Q--) {
		int q; std::cin >> q;
		if(q == 0) {
			int l, r, b, c;
			std::cin >> l >> r >> b >> c;
			A.apply(l, r, {b, c});
		}
		else {
			int i; std::cin >> i;
			std::cout << A.get(i).val() << '\n';
		}
	}
}