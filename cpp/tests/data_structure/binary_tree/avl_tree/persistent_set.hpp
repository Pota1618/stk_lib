#pragma once

#include "stk_experimental/persistent_avl_tree.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/set/context.hpp"
#include "tests/support/set/naive.hpp"
#include "tests/support/set/query.hpp"
#include "tests/support/variant_query.hpp"

#include "stk/math/algebraic_structures.hpp"

#include <iostream>

namespace stk::test {

void avl_tree_persistent_set_test() {
    namespace st = stk::test;
    namespace sts = stk::test::set;
    {
		using monoid_type = stk::add_monoid<int>;
        using key_type = monoid_type::value_type;
		using node_type = stk::experimental::avl_tree_node<monoid_type>;
		using tree_type = stk::experimental::basic_avl_tree<node_type, true>;
		using set_type = stk::experimental::persistent_binary_tree_set<tree_type>;
        using naive_type = sts::naive_set<key_type>;
		
        using query_type = stk::test::variant_query<
            sts::query_persistent_insert<key_type>,
            sts::query_persistent_erase<key_type>,
            sts::query_persistent_prod<key_type>
        >;
        
        using context_type = sts::foldable_set_context<monoid_type>;
        using state_type = sts::persistent_set_state<set_type, naive_type>;
        
        auto test_func = st::test_random_persistent_operations<set_type, naive_type, query_type, context_type, state_type>;
        std::set<key_type> st;
        test_func(st, 123);
	}
    
    std::cout << "OK : avl tree persistent set test\n";
}

} // namespace stk::test
