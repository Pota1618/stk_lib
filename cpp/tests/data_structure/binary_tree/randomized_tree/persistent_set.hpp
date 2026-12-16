#include "stk/data_structure/binary_tree/persistent_binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/data_structure/test_random_persistent_operations.hpp"

#include "tests/support/set/context.hpp"
#include "tests/support/set/naive.hpp"
#include "tests/support/set/query.hpp"
#include "tests/support/variant_query.hpp"

#include "stk/math/algebraic_structures.hpp"

#include <iostream>

namespace stk::test {

void randomized_tree_persistent_set_test() {
    using M = add_monoid<int>;
    using Key = M::value_type;
    using Tree = stk::persistent_foldable_randomized_tree<M>;
    using Set = stk::persistent_binary_tree_set<Tree>;
    using NaiveSet = stk::test::set::naive_set<Key>;
    using Query = stk::test::variant_query<
        stk::test::set::query_persistent_insert<Key>,
        stk::test::set::query_persistent_erase<Key>,
        stk::test::set::query_persistent_prod<Key>
    >;
    using Context = stk::test::set::foldable_set_context<M>;
    using State = stk::test::set::persistent_set_state<Set, NaiveSet>;
    
    auto test_func = stk::test::test_random_persistent_operations<Set, NaiveSet, Query, Context, State>;
    
    std::set<Key> st;
    test_func(st, 123);
    
    random_generator rng;
    for(int i = 0; i < 1000; ++i) {
        st.emplace(rng.template integer<Key>());
    }
    test_func(st, 123);
    
    std::cout << "OK : randomized tree persistent set test\n";
}

} // namespace stk::test
