#pragma once

#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/map/context.hpp"
#include "tests/support/map/naive.hpp"
#include "tests/support/map/query.hpp"
#include "tests/support/variant_query.hpp"

#include <iostream>

namespace stk::test {

void randomized_tree_persistent_map_test() {
	namespace st = stk::test::map;
	
    random_generator rng;
	
	// persistent map
	{
		using key_type = int;
		using value_type = int;
		using tree_type = stk::persistent_randomized_tree<std::pair<const key_type, value_type>>;
		using map_type = stk::basic_binary_tree_map<tree_type>;
		
		using naive_type = st::naive_map<key_type, value_type>;
		
		using query_type = stk::test::variant_query<
			st::persistent_insert<key_type, value_type>,
			st::persistent_erase<key_type>,
			st::persistent_at<key_type>,
			st::persistent_count<key_type>,
			st::persistent_set<key_type, value_type>
		>;
		
		using context_type = st::map_context<key_type, value_type>;
		using state_type = st::persistent_map_state<map_type, naive_type>;
		
		const auto test_func = stk::test::test_random_persistent_operations<map_type, naive_type, query_type, context_type, state_type>;
		
        test_func({}, 123);
        {
			std::map<key_type, value_type> mp;
            value_generator<key_type> key_gen;
            value_generator<key_type> val_gen;
            for(int i = 0; i < 100; ++i) mp[key_gen(rng)] = val_gen(rng);
            test_func(mp, 1234);
        }
		std::cout << "OK : randomized tree persistent map test\n";
	}
	
	// persisten foldable map
	{
		using key_type = int;
		using value_monoid_type = add_monoid<int>;
		using monoid_type = foldable_map_node_monoid<int, value_monoid_type>;
		using value_type = value_monoid_type::value_type;
		
		using tree_type = stk::persistent_foldable_randomized_tree<monoid_type>;
		using map_type = stk::basic_binary_tree_map<tree_type>;
		
		using naive_type = st::naive_map<key_type, value_type>;
		
		using query_type = stk::test::variant_query<
			st::persistent_insert<key_type, value_type>,
			st::persistent_erase<key_type>,
			st::persistent_at<key_type>,
			st::persistent_count<key_type>,
			st::persistent_set<key_type, value_type>,
			st::persistent_prod<key_type>
		>;
		
		using context_type = st::foldable_map_context<key_type, value_type, value_monoid_type>;
		using state_type = st::persistent_map_state<map_type, naive_type>;
		
		const auto test_func = stk::test::test_random_persistent_operations<map_type, naive_type, query_type, context_type, state_type>;
		
        test_func({}, 123);
        {
			std::map<key_type, value_type> mp;
            value_generator<key_type> key_gen;
            value_generator<value_type> val_gen;
            for(int i = 0; i < 100; ++i) mp[key_gen(rng)] = val_gen(rng);
            test_func(mp, 1234);
        }
		std::cout << "OK : randomized tree persisten foldable map test\n";
	}
}

} // namespace stk::test
