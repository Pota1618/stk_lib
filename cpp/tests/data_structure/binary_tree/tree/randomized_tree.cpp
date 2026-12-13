#include "tests/data_structure/binary_tree/array/binary_tree_array.hpp"
#include "tests/data_structure/binary_tree/array/lazy_binary_tree_array.hpp"
#include "tests/data_structure/binary_tree/array/persistent_binary_tree_array.hpp"
#include "tests/data_structure/binary_tree/array/persistent_lazy_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "stk/math/algebraic_structures.hpp"

int main() {
	using MM = stk::range_set_range_composite<stk::modint998244353>;
	using Tree = stk::randomized_tree<int>;
	using LazyTree = stk::lazy_randomized_tree<MM>;
	using PersistentTree = stk::persistent_randomized_tree<int>;
	using PersistentLazyTree = stk::persistent_lazy_randomized_tree<MM>;
	
	stk::test::test_binary_tree_array<Tree>();
	stk::test::test_lazy_binary_tree_array<LazyTree, MM>();
	stk::test::test_persistent_binary_tree_array<PersistentTree>();
	stk::test::test_persistent_lazy_binary_tree_array<PersistentLazyTree, MM>();
}
