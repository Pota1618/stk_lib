#pragma once

#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/array/context.hpp"
#include "tests/support/array/query.hpp"
#include "tests/support/array/naive.hpp"

#include "tests/support/variant_query.hpp"
#include "tests/support/persistent_query.hpp"

#include "stk/math/algebraic_structures.hpp"
#include <iostream>

namespace stk::test {

void randomized_tree_persistent_array_test() {
    namespace st = stk::test::array;
    
    random_generator rng;
	
    // persistent array
	{
		using key_type = int;
		using tree_type = stk::persistent_randomized_tree<key_type>;
		using array_type = stk::basic_binary_tree_array<tree_type>;
		
		using naive_type = st::naive_array<key_type>;
		
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			st::query_split
		>;
		
    	using context_type = st::array_context<key_type>;
		using state_type = st::persistent_array_state<array_type, st::naive_array<key_type>>;
		
		const auto test_func = stk::test::test_random_persistent_operations<array_type, naive_type, query_type, context_type, state_type>;
		test_func({}, 123);
        {
            std::vector<key_type> vec;
            value_generator<key_type> gen;
            for(int i = 0; i < 1000; ++i) vec.emplace_back(gen(rng));
            test_func(vec, 1234);
        }
		std::cout << "OK : randomized tree persistent array test\n";
	}
	
	// persistent foldable array
	{
		using monoid_type = stk::affine_monoid<stk::modint998244353>;
		using tree_type = stk::persistent_foldable_randomized_tree<monoid_type>;
		using array_type = stk::basic_binary_tree_array<tree_type>;
		
		using key_type = monoid_type::value_type;
		using naive_type = st::naive_array<key_type>;
		
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			st::query_split
		>;
		
    	using context_type = st::foldable_array_context<monoid_type>;
		using state_type = st::persistent_array_state<array_type, st::naive_array<key_type>>;
		
		const auto test_func = stk::test::test_random_persistent_operations<array_type, naive_type, query_type, context_type, state_type>;
		test_func({}, 123);
        {
            std::vector<key_type> vec;
            value_generator<key_type> gen;
            for(int i = 0; i < 1000; ++i) vec.emplace_back(gen(rng));
            test_func(vec, 1234);
        }
		std::cout << "OK : randomized tree persistent foldable array test\n";
	}
}

} // namespace stk::test
