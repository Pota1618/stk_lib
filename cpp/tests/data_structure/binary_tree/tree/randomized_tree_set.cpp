#include "tests/data_structure/binary_tree/binary_tree_set.hpp"
#include "tests/support/variant_query.hpp"

int main() {
    using Key = int;
    using Tree = stk::randomized_tree<Key>;
    using Set = stk::binary_tree_set<Tree>;
    using Context = stk::test::set_context<Key>;
    using Query = stk::test::variant_query<stk::test::query_insert<Key>>;
    stk::test::test_random_set_operations<Set, Query, Context>(123);
}
