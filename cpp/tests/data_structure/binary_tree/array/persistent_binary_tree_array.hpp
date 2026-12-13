#pragma once

#include "stk/data_structure/binary_tree/array/persistent_binary_tree_array.hpp"
#include "tests/support/value_generator.hpp"
#include "tests/support/array_query.hpp"

namespace stk::test {

template <class Array>
void test_random_persistent_array_operations(const int N, const std::uint64_t seed) {
    using T = Array::key_type;
    using Context = array_context<T>;
    
    std::vector<Array> A(1);
    std::vector<naive_array<T>> B(1);
    
    Context context(seed);
    
    for(int i = 0; i < N; ++i) {
        auto x = context.key_gen(context.rng);
        A[0] = A[0].insert(i, x);
        B[0].insert(i, x);
    }
    
    using query_type = variant_query<
        persistent_array_query<query_insert<T, true>>,
        persistent_array_query<query_erase<true>>,
        persistent_array_query<query_get>,
        persistent_array_query<query_set<T, true>>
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

template <binary_tree_concept Tree>
void test_persistent_binary_tree_array() {
    test_random_persistent_array_operations<persistent_binary_tree_array<Tree>>(0, 421);
    test_random_persistent_array_operations<persistent_binary_tree_array<Tree>>(100, 421);
}

} // namespace stk::test
