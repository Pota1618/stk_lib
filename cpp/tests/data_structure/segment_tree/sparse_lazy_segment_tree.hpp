#pragma once

#include "stk/data_structure/segment_tree/sparse_lazy_segment_tree.hpp"
#include "stk/math/algebraic_structures.hpp"

#include "tests/support/value_generator.hpp"

#include <iostream>

namespace stk::test {

void test_persistent_sparse_lazy_segment_tree() {
	using MM = stk::range_affine_range_sum<int>;
	using Seg = stk::sparse_lazy_segment_tree<MM, true>;
	
	int max_n = 1000;
	stk::test::random_generator rng;
	stk::test::value_generator<MM::lazy_monoid::value_type> lazy_gen;
	
	std::vector<Seg> A(1);
	std::vector<std::vector<int>> B(1, std::vector<int>(max_n, MM::data_monoid::e()));
	
	const auto query_apply = [&]() {
		int64_t t = rng.integer((int64_t)0, (int64_t)A.size());
		auto [l, r] = rng.range(max_n);
		auto f = lazy_gen(rng);
		A.emplace_back(A[t].apply(l, r, f));
		B.emplace_back(B[t]);
		
		for(int i = l; i < r; ++i) {
			B.back()[i] = MM::mapping(f, B.back()[i]);
		}
	};
	
	const auto query_prod = [&]() {
		int64_t t = rng.integer((int64_t)0, (int64_t)A.size());
		auto [l, r] = rng.range(max_n);
		
		auto res_a = A[t].prod(l, r);
		auto res_b = MM::data_monoid::e();
		for(int i = l; i < r; ++i) {
			res_b = MM::data_monoid::op(B[t][i], res_b);
		}
		
		assert(res_a == res_b);
	};
	
	for(int qi = 0; qi < 2000; ++qi) {
		int q = rng.integer(0, 2);
		if(q == 0) {
			query_apply();
		}
		else if(q == 1) {
			query_prod();
		}
	}
	
	std::cout << "OK : persistent sparse lazy segment tree test\n";
}

} // namespace stk::test
