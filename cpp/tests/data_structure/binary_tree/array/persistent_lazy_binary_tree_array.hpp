#pragma once

#include "stk/data_structure/binary_tree/array/persistent_lazy_binary_tree_array.hpp"
#include "tests/support/array_query.hpp"
#include <iostream>
namespace stk::test {

template <class Array, map_monoid_concept MM>
void test_random_persistent_lazy_array_operations(const int N, const std::uint64_t seed) {
    using key_type = Array::key_type;
    using lazy_type = Array::lazy_type;
    using Context = lazy_array_context<MM>;
    
    std::vector<Array> A(1);
    std::vector<naive_array<key_type>> B(1);
    
    Context context(seed);
    
    for(int i = 0; i < N; ++i) {
        auto x = context.key_gen(context.rng);
        A[0] = A[0].insert(i, x);
        B[0].insert(i, x);
    }
    
    using query_type = variant_query<
        persistent_array_query<query_insert<key_type, true>>,
        persistent_array_query<query_erase<true>>,
        persistent_array_query<query_get>,
        persistent_array_query<query_set<key_type, true>>,
        persistent_array_query<query_prod>,
        persistent_array_query<query_apply<lazy_type, true>>
    >;
    
    for(int i = 0; i < 100; ++i) {
        std::int64_t time = context.rng.integer((std::int64_t)0, (std::int64_t)A.size());
        persistent_array_state state{A, B, (std::int64_t)A.size(), time};
        auto query = query_type::generate(context, state);
        query.execute(A, B, context);
    }
    
    for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}

template <persistent_lazy_binary_tree_concept Tree, map_monoid_concept MM>
void test_persistent_lazy_binary_tree_array() {
    test_random_persistent_lazy_array_operations<persistent_lazy_binary_tree_array<Tree>, MM>(0, 123);
    test_random_persistent_lazy_array_operations<persistent_lazy_binary_tree_array<Tree>, MM>(100, 123);
}

} // namespace stk::test
