#pragma once

#include "stk/data_structure/binary_tree/array/lazy_binary_tree_array.hpp"
#include "tests/support/naive_array.hpp"
#include "tests/support/array_query.hpp"

namespace stk::test {

template <class Array, map_monoid_concept MM>
void test_random_lazy_array_operations(const int N, const std::uint64_t seed) {
	using key_type = Array::key_type;
	using lazy_type = Array::lazy_type;
	using Context = lazy_array_context<MM>;
	
	Array A;
	naive_array<key_type> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert<key_type, false> q{i, context.key_gen(context.rng)};
		q.execute(A, B, context);
	}
	
	using query_generator_type = variant_query<
		query_insert<key_type, false>, 
		query_erase<false>, 
		query_set<key_type, false>, 
		query_get,
		query_apply<lazy_type, false>,
		query_prod
	>;
	
	query_generator_type qgen;
	
	for(int i = 0; i < 10000; ++i) {
		array_state state{A.size()};
		auto query = qgen.generate(context, state);
		query.execute(A, B, context);
	}
	
	for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}

template <lazy_binary_tree_concept Tree, map_monoid_concept MM>
void test_lazy_binary_tree_array() {
	using Array = lazy_binary_tree_array<Tree>;
	test_random_lazy_array_operations<Array, MM>(0, 123);
	test_random_lazy_array_operations<Array, MM>(1000, 1234);
}

} // namespace stk::test
