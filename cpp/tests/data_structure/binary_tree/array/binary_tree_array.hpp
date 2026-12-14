#pragma once

#include "stk/data_structure/binary_tree/array/binary_tree_array.hpp"
#include "tests/support/naive_array.hpp"
#include "tests/support/array_query.hpp"

#include <iostream>

namespace stk::test {

template <class Array, class Query>
void test_random_array_operations(const int N, const std::uint64_t seed) {
	using T = Array::key_type;
	using Context = array_context<T>;
	using State = array_state;
	
	Array A;
	naive_array<T> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert<T, false> q{i, context.key_gen(context.rng)};
		q.execute(A, B, context);
	}
	
	using query_type = Query;
	static_assert(
		query_concept<
			query_type,
			Context,
			State
		>
	);
	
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
