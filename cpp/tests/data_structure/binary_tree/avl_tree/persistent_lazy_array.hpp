#pragma once

#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/array/context.hpp"
#include "tests/support/array/naive.hpp"
#include "tests/support/array/query.hpp"
#include "tests/support/variant_query.hpp"
#include "tests/support/persistent_query.hpp"

#include "stk/math/algebraic_structures.hpp"
#include <iostream>

namespace stk::test {

void avl_tree_persistent_lazy_array_test() {
    namespace st = stk::test::array;
	
    random_generator rng;
    
	// persistent lazy array
	{
		using map_monoid_type = stk::range_affine_range_sum<modint998244353>;
		using key_type = map_monoid_type::data_monoid::value_type;
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using tree_type = stk::persistent_lazy_avl_tree<map_monoid_type>;
		using array_type = stk::basic_binary_tree_array<tree_type>;
		
		using naive_type = st::naive_array<key_type>;
		
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			stk::test::persistent_query<st::query_apply<lazy_type, true>>,
			st::query_split,
			st::query_slice
		>;
		
		using context_type = st::lazy_array_context<map_monoid_type>;
		using state_type = st::persistent_array_state<array_type, naive_type>;
		
		const auto test_func = stk::test::test_random_persistent_operations<array_type, naive_type, query_type, context_type, state_type>;
		
		{
			std::vector<key_type> vec = {0,1,2,3,4,5,6,7,8};
			stk::test::test_random_persistent_operations<array_type, naive_type,
				stk::test::variant_query<
					stk::test::persistent_query<st::query_apply<lazy_type, true>>,
					stk::test::persistent_query<st::query_get>
				>, context_type, state_type>(vec, 0);
			std::cout << "OK : persistent apply and get\n";
		}
		
		test_func({}, 123);
        {
            std::vector<key_type> vec = {1,2,3};
            value_generator<key_type> gen;
            for(int i = 0; i < 1000; ++i) vec.emplace_back(gen(rng));
            test_func(vec, 12345);
            test_func(vec, 123456);
            test_func(vec, 1234567);
        }
		
		std::cout << "OK : avl tree persistent lazy array test\n";
	}
	
	// reversible array
	{
		using map_monoid_type = stk::range_set_range_composite<stk::modint998244353>;
		using tree_type = stk::persistent_reversible_lazy_avl_tree<map_monoid_type>;
		using array_type = stk::basic_binary_tree_array<tree_type>;
		
		using key_type = map_monoid_type::data_monoid::value_type;
		using naive_type = st::naive_array<key_type>;
		
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			stk::test::persistent_query<st::query_apply<lazy_type, true>>,
			stk::test::persistent_query<st::query_reverse<true>>,
			st::query_split,
			st::query_slice
		>;
		
		using context_type = st::lazy_array_context<map_monoid_type>;
		using state_type = st::persistent_array_state<array_type, naive_type>;
		
		const auto test_func = stk::test::test_random_persistent_operations<array_type, naive_type, query_type, context_type, state_type>;
		test_func({}, 123);
        {
            std::vector<key_type> vec;
            value_generator<key_type> gen;
            for(int i = 0; i < 1000; ++i) vec.emplace_back(gen(rng));
            test_func(vec, 1234);
        }
		std::cout << "OK : avl tree persistent reversible lazy array test\n";
	}
}

} // namespace stk::test
