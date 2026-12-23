#pragma once

#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"
#include "stk/data_structure/binary_tree/binary_tree_set.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/set/context.hpp"
#include "tests/support/set/naive.hpp"
#include "tests/support/set/query.hpp"
#include "tests/support/variant_query.hpp"

#include "stk/math/algebraic_structures.hpp"

#include <iostream>

namespace stk::test {

void randomized_tree_persistent_set_test() {
    namespace st = stk::test;
    namespace sts = stk::test::set;
    
    // foldable persistent set
    {
		using monoid_type = stk::add_monoid<int>;
        using key_type = monoid_type::value_type;
		using tree_type = stk::persistent_foldable_randomized_tree<monoid_type>;
		using set_type = stk::basic_binary_tree_set<tree_type>;
        using naive_type = sts::naive_set<key_type>;
		
        using query_type = stk::test::variant_query<
            sts::query_persistent_insert<key_type>
            // sts::query_persistent_erase<key_type>,
            // sts::query_persistent_prod<key_type>
        >;
        
        using context_type = sts::foldable_set_context<monoid_type>;
        using state_type = sts::persistent_set_state<set_type, naive_type>;
        
        auto test_func = st::test_random_persistent_operations<set_type, naive_type, query_type, context_type, state_type>;
        
        // 重複が 7 つ目にはじめてあらわれるケース
        {
            std::vector<set_type> sts(1);
            std::vector<int> vec = {1014995745,-900030141,369241072,2039117133,1449367874,-1966403126,2039117133};
            // std::vector<int> vec = {1, 1};
            for(int a : vec)
                sts.emplace_back(sts.back().insert(a).first);
        }
        
        std::set<key_type> st;
        test_func(st, 123);
        
        {
            random_generator rng;
            value_generator<key_type> gen;
            for(int i = 0; i < 100; ++i) st.emplace(gen(rng));
            test_func(st, 123);
        }
        
        std::cout << "OK : randomized tree persistent set test\n";
	}
    
    // foldable persistent multiset
    {
		using monoid_type = stk::add_monoid<int>;
        using key_type = monoid_type::value_type;
		using tree_type = stk::persistent_foldable_randomized_tree<monoid_type>;
		using set_type = stk::binary_tree_multiset<tree_type>;
        using naive_type = sts::naive_multiset<key_type>;
		
        using query_type = stk::test::variant_query<
            sts::query_persistent_insert_multi<key_type>,
            sts::query_persistent_erase<key_type>,
            sts::query_persistent_prod<key_type>
        >;
        
        using context_type = sts::foldable_set_context<monoid_type>;
        using state_type = sts::persistent_set_state<set_type, naive_type>;
        
        auto test_func = st::test_random_persistent_operations<set_type, naive_type, query_type, context_type, state_type>;
        std::multiset<key_type> st;
        test_func(st, 123);
        {
            random_generator rng;
            value_generator<key_type> gen;
            for(int i = 0; i < 100; ++i) st.emplace(gen(rng));
            test_func(st, 123);
        }
        
        std::cout << "OK : randomized tree persistent multiset test\n";
	}
}

} // namespace stk::test
