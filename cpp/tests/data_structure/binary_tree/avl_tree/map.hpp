#pragma once

#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree.hpp"

#include "tests/data_structure/test_random_operations.hpp"
#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/map/context.hpp"
#include "tests/support/map/naive.hpp"
#include "tests/support/map/query.hpp"
#include "tests/support/variant_query.hpp"

#include <iostream>

namespace stk::test {

void avl_tree_map_test() {
	namespace st = stk::test::map;
	
    random_generator rng;
    
	// standard map
	{
		using key_type = int;
		using value_type = int;
		using tree_type = stk::avl_tree<std::pair<const key_type, value_type>>;
		using map_type = stk::basic_binary_tree_map<tree_type>;
		
		using naive_type = st::naive_map<key_type, value_type>;
		
		using query_type = stk::test::variant_query<
			st::query_insert<key_type, value_type>,
			st::query_erase<key_type>,
			st::query_at<key_type>,
			st::query_count<key_type>,
			st::query_set<key_type, value_type>
		>;
		
		using context_type = st::map_context<key_type, value_type>;
		using state_type = st::map_state<map_type, naive_type>;
		
		const auto test_func = stk::test::test_random_operations<map_type, naive_type, query_type, context_type, state_type>;
		
        test_func({}, 123);
        
        {
			std::map<key_type, value_type> mp;
            value_generator<key_type> key_gen;
            value_generator<key_type> val_gen;
            for(int i = 0; i < 1000; ++i) mp[key_gen(rng)] = val_gen(rng);
            test_func(mp, 1234);
        }
		std::cout << "OK : avl tree map test\n";
	}
	
	// persistent map
	{
		using key_type = int;
		using value_type = int;
		using tree_type = stk::persistent_avl_tree<std::pair<const key_type, value_type>>;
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
		
		// existing key insertions.
		{
			map_type mp;
			for(int x : {2, 2}) {
				mp = mp.set(x, 0);
			}
			assert(mp.size() == 1);
		}
		{
			map_type mp;
			for(int x : {2, 2}) {
				mp = mp.insert(std::make_pair(x, 0)).first;
			}
			assert(mp.size() == 1);
		}
		
		// random tests
        test_func({}, 123);
        {
			std::map<key_type, value_type> mp;
            value_generator<key_type> key_gen;
            value_generator<key_type> val_gen;
            for(int i = 0; i < 100; ++i) mp[key_gen(rng)] = val_gen(rng);
            test_func(mp, 1234);
        }
		std::cout << "OK : avl tree persistent map test\n";
	}
}

} // namespace stk::test
