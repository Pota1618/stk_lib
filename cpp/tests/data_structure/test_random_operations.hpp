#pragma once

#include <cstdint>

namespace stk::test {

template <class TestType, class NaiveType, class Query, class Context, class State>
void test_random_operations(const typename NaiveType::data_type& data, const std::uint64_t seed) {
	NaiveType B(data);
	TestType A(data);
	
	Context context(seed);
	
	for(int i = 0; i < 1000; ++i) {
		State state(A, B);
		Query query = Query::generate(context, state);
		query.execute(A, B, context);
	}
	
	// for(const auto& [k, v] : context.cnt) {
	// 	printf("%-8s %d\n", k.c_str(), v);
	// }
}

} // namespace stk::test
