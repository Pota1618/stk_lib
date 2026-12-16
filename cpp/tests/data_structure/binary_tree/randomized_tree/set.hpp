#include "stk/data_structure/binary_tree/binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/data_structure/test_random_operations.hpp"

#include "tests/support/set/context.hpp"
#include "tests/support/set/naive.hpp"
#include "tests/support/set/query.hpp"
#include "tests/support/variant_query.hpp"

#include <iostream>

namespace stk::test {

void randomized_tree_set_test() {
    using Key = int;
    using Tree = stk::randomized_tree<Key>;
    using Set = stk::binary_tree_set<Tree>;
    using NaiveSet = stk::test::set::naive_set<Key>;
    using Query = stk::test::variant_query<stk::test::set::query_insert<Key>>;
    using Context = stk::test::set::set_context<Key>;
    using State = stk::test::set::set_state;
    
    std::set<Key> st;
    stk::test::test_random_operations<Set, NaiveSet, Query, Context, State>(st, 123);
    
    std::cout << "OK : randomized tree set test\n";
}

} // namespace stk::test
