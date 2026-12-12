#pragma once

#include "stk/data_structure/binary_tree/array/binary_tree_array.hpp"
#include "tests/support/naive_array.hpp"
#include "tests/support/array_query.hpp"
#include "tests/support/array_test_context.hpp"

#include <iostream>

namespace stk::test {

template <class Array>
void test_random_array_operations(const int N, const std::uint64_t seed) {
	using T = Array::key_type;
	using Context = array_test_context<T>;
	
	Array A;
	naive_array<T> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert q{i, context.key_gen(context.rng)};
		q.execute(A, B, context);
	}
	
	using query_generator_type = variant_query<
		query_insert<T>, 
		query_erase, 
		query_set<T>, 
		query_get
	>;
	static_assert(
		query_concept<
			query_generator_type,
			array_test_context<T>,
			array_test_state
		>
	);
	
	query_generator_type qgen;
	
	for(int i = 0; i < 10000; ++i) {
		array_test_state state{A.size()};
		auto query = qgen.generate(context, state);
		query.execute(A, B, context);
	}
	
	for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}
	
template <binary_tree_concept Tree>
void test_binary_tree_array() {
	test_random_array_operations<binary_tree_array<Tree>>(0, 123);
	test_random_array_operations<binary_tree_array<Tree>>(1000, 1234);
}
	
} // namespace stk::test
