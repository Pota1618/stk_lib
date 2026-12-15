#pragma once

namespace stk::test {

template <class Query>
struct persistent_query {
    std::int64_t t;
    Query q;
    
    persistent_query(std::int64_t t, Query q) : t(t), q(q) {}
    
    template <class State>
    static bool available(const State& state) { 
        return Query::available(state.make_non_persistent());
    }
    
    template <class Context, class State>
    static auto generate(Context& context, const State& state) {
        Query new_q = Query::generate(context, state.make_non_persistent());
        return persistent_query<Query>(state.time, new_q);
    }
    
    template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const {
        q.execute(actual[t], expected[t], context);
    }
    
    template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const 
    requires Query::is_persistent {
        auto [a, b] = q.execute(actual[t], expected[t], context);
        actual.emplace_back(a);
        expected.emplace_back(b);
    }
};

} // namespace stk::test
