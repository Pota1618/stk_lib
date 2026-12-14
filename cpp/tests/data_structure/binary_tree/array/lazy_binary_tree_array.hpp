#pragma once

#include "stk/data_structure/binary_tree/array/lazy_binary_tree_array.hpp"
#include "tests/support/naive_array.hpp"
#include "tests/support/array_query.hpp"

namespace stk::test {

template <class Array, class Query, map_monoid_concept MM>
void test_random_lazy_array_operations(const int N, const std::uint64_t seed) {
	using key_type = Array::key_type;
	// using lazy_type = Array::lazy_type;
	using Context = lazy_array_context<MM>;
	using State = array_state;
	
	Array A;
	naive_array<key_type> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert<key_type, false> q{i, context.key_gen(context.rng)};
		q.execute(A, B, context);
	}
	
	using query_type = Query;
	
	for(int i = 0; i < 10000; ++i) {
		State state{A.size()};
		query_type query = query_type::generate(context, state);
		query.execute(A, B, context);
	}
	
	for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}

} // namespace stk::test
