#include "tests/data_structure/binary_tree/binary_tree_array.hpp"
#include "tests/data_structure/binary_tree/persistent_binary_tree_array.hpp"
#include "tests/support/persistent_query.hpp"

#include "stk/data_structure/binary_tree/array/persistent_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/array/persistent_lazy_binary_tree_array.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "stk/math/algebraic_structures.hpp"

#include <iostream>

int main() {
	namespace st = stk::test::array;
	
	// standard array
	{
		using key_type = int;
		using tree_type = stk::randomized_tree<key_type>;
		using array_type = stk::binary_tree_array<tree_type>;
		
		using query_type = stk::test::variant_query<
			st::query_insert<key_type, false>, 
			st::query_erase<false>,
			st::query_set<key_type, false>, 
			st::query_get
		>;
		
		using context_type = st::array_context<key_type>;
		
		st::test_random_array_operations<array_type, query_type, context_type>(0, 123);
		st::test_random_array_operations<array_type, query_type, context_type>(1000, 1234);
	
		std::cout << "Range based for test" << std::endl;
		std::vector<key_type> vec(10);
		array_type A(vec);
		for(const auto a : A) std::cout << a << " ";
		std::cout << std::endl;
	}
	
	// foldable array
	{
		using monoid_type = stk::affine_monoid<stk::modint998244353>;
		using tree_type = stk::foldable_randomized_tree<monoid_type>;
		using array_type = stk::binary_tree_array<tree_type>;
		
		using key_type = monoid_type::value_type;
		using query_type = stk::test::variant_query<
			st::query_insert<key_type, false>, 
			st::query_erase<false>,
			st::query_set<key_type, false>, 
			st::query_get,
			st::query_prod
		>;
		
		using context_type = st::foldable_array_context<monoid_type>;
		
		st::test_random_array_operations<array_type, query_type, context_type>(0, 123);
		st::test_random_array_operations<array_type, query_type, context_type>(1000, 1234);
	}
	
	// lazy array
	{
		using map_monoid_type = stk::range_affine_range_sum<stk::modint998244353>;
		using tree_type = stk::lazy_randomized_tree<map_monoid_type>;
		using array_type = stk::lazy_binary_tree_array<tree_type>;
		
		using key_type = map_monoid_type::data_monoid::value_type;
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using query_type = stk::test::variant_query<
			st::query_insert<key_type, false>, 
			st::query_erase<false>, 
			st::query_set<key_type, false>, 
			st::query_get,
			st::query_apply<lazy_type, false>,
			st::query_prod
		>;
		
		using context_type = st::lazy_array_context<map_monoid_type>;
		
		st::test_random_array_operations<array_type, query_type, context_type>(0, 123);
		st::test_random_array_operations<array_type, query_type, context_type>(1000, 1234);
	
		std::cout << "Range based for test" << std::endl;
		std::vector<key_type> vec(10);
		array_type A(vec);
		for(auto a : A) std::cout << a.val() << " ";
		std::cout << std::endl;
	}
	
	// reversible lazy array
	{
		using map_monoid_type = stk::range_set_range_composite<stk::modint998244353>;
		using tree_type = stk::reversible_lazy_randomized_tree<map_monoid_type>;
		using array_type = stk::lazy_binary_tree_array<tree_type>;
		
		using key_type = map_monoid_type::data_monoid::value_type;
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using query_type = stk::test::variant_query<
			st::query_insert<key_type, false>, 
			st::query_erase<false>, 
			st::query_set<key_type, false>, 
			st::query_get,
			st::query_apply<lazy_type, false>,
			st::query_prod,
			st::query_reverse<false>
		>;
		
		using context_type = st::lazy_array_context<map_monoid_type>;
		
		st::test_random_array_operations<array_type, query_type, context_type>(0, 123);
		st::test_random_array_operations<array_type, query_type, context_type>(1000, 1234);
	}
	
	// persistent array
	{
		using key_type = int;
		using tree_type = stk::persistent_randomized_tree<key_type>;
		using array_type = stk::persistent_binary_tree_array<tree_type>;
		
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			st::query_split
		>;
		
    	using context_type = st::array_context<key_type>;
		
		st::test_random_persistent_array_operations<array_type, query_type, context_type>(0, 421);
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(100, 421);
	
		std::cout << "Range based for test" << std::endl;
		std::vector<key_type> vec(10);
		array_type A(vec);
		for(auto a : A) std::cout << a << " ";
		std::cout << std::endl;
	}
	
	// persistent foldable array
	{
		using monoid_type = stk::affine_monoid<stk::modint998244353>;
		using tree_type = stk::persistent_foldable_randomized_tree<monoid_type>;
		using array_type = stk::persistent_binary_tree_array<tree_type>;
		
		using key_type = monoid_type::value_type;
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			st::query_split
		>;
		
    	using context_type = st::foldable_array_context<monoid_type>;
		
		st::test_random_persistent_array_operations<array_type, query_type, context_type>(0, 421);
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(100, 421);
	}
	
	// persistent lazy array
	{
		using map_monoid_type = stk::range_set_range_composite<stk::modint998244353>;
		using tree_type = stk::persistent_lazy_randomized_tree<map_monoid_type>;
		using array_type = stk::persistent_lazy_binary_tree_array<tree_type>;
		
		using key_type = map_monoid_type::data_monoid::value_type;
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			stk::test::persistent_query<st::query_apply<lazy_type, true>>,
			st::query_split
		>;
		
    	using context_type = st::lazy_array_context<map_monoid_type>;
		
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(0, 123);
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(100, 123);
	}
	
	// persistent reversible lazy array
	{
		using map_monoid_type = stk::range_set_range_composite<stk::modint998244353>;
		using tree_type = stk::persistent_reversible_lazy_randomized_tree<map_monoid_type>;
		using array_type = stk::persistent_lazy_binary_tree_array<tree_type>;
		
		using key_type = map_monoid_type::data_monoid::value_type;
		using lazy_type = map_monoid_type::lazy_monoid::value_type;
		using query_type = stk::test::variant_query<
			stk::test::persistent_query<st::query_insert<key_type, true>>,
			stk::test::persistent_query<st::query_erase<true>>,
			stk::test::persistent_query<st::query_get>,
			stk::test::persistent_query<st::query_set<key_type, true>>,
			stk::test::persistent_query<st::query_prod>,
			stk::test::persistent_query<st::query_apply<lazy_type, true>>,
			stk::test::persistent_query<st::query_reverse<true>>,
			st::query_split
		>;
		
		using context_type = st::lazy_array_context<map_monoid_type>;
		
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(0, 123);
    	st::test_random_persistent_array_operations<array_type, query_type, context_type>(100, 123);
	
		std::cout << "Range based for test" << std::endl;
		std::vector<key_type> vec(10);
		array_type A(vec);
		for(auto a : A) std::cout << a.first.val() << " ";
		std::cout << std::endl;
	}
}
