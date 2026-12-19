#pragma once

#include <vector>
#include <cstdint>

namespace stk::test {

template <class TestType, class NaiveType, class Query, class Context, class State>
void test_random_persistent_operations(const typename NaiveType::data_type& data, const std::uint64_t seed) {
    std::vector<TestType> A;
    std::vector<NaiveType> B;
    A.emplace_back(data);
    B.emplace_back(data);
    
    Context context(seed);
    
    using query_type = Query;
    
    for(int i = 0; i < 1000; ++i) {
        std::int64_t time = context.rng.integer((std::int64_t)0, (std::int64_t)A.size());
        State state(A, B, time);
        auto query = query_type::generate(context, state);
        query.execute(A, B, context);
        
        for(int j = 0; j < (int)B.size(); ++j) {
            assert(A[j].size() == B[j].size());
        }
    }
}

} // namespace stk::test
