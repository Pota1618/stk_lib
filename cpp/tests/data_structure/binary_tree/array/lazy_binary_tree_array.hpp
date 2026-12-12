#pragma once

#include "stk/data_structure/binary_tree/array/lazy_binary_tree_array.hpp"
#include "tests/support/naive_array.hpp"
#include "tests/support/array_query.hpp"
#include "tests/support/array_test_context.hpp"

namespace stk::test {

template <class Array, MapMonoid MM>
void test_random_lazy_array_operations(const int N, const std::uint64_t seed) {
	using key_type = Array::key_type;
	using lazy_type = Array::lazy_type;
	using Context = lazy_array_test_context<MM>;
	
	Array A;
	naive_array<key_type> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert q{i, context.key_gen(context.rng)};
		execute<Array, naive_array<key_type>, Context>(A, B, q);
	}
	
	using query_generator_type = variant_query_generator<
		query_insert<key_type>, 
		query_erase, 
		query_set<key_type>, 
		query_get,
		query_apply<lazy_type>,
		query_prod
	>;
	
	query_generator_type qgen;
	
	for(int i = 0; i < 10000; ++i) {
		array_test_state state{A.size()};
		auto query = qgen.generate(context, state);
		std::visit([&](const auto& q) {
			execute<Array, naive_array<key_type>, Context>(A, B, q);
		}, query);
	}
	
	std::cout << "OK\n";
}

template <lazy_binary_tree_concept Tree, MapMonoid MM>
void test_lazy_binary_tree_array() {
	using Array = lazy_binary_tree_array<Tree>;
	test_random_lazy_array_operations<Array, MM>(0, 123);
	test_random_lazy_array_operations<Array, MM>(1000, 1234);
}

} // namespace stk::test
