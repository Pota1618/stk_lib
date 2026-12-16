#pragma once

namespace stk::test::set {

template <class T>
struct query_insert {
    T key;
    
    using query_type = query_insert;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State&) {
        return query_type{ context.key_gen(context.rng) };
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto [it_a, inserted_a] = actual.insert(key);
        auto [it_b, inserted_b] = expected.insert(key);
        assert(*it_a == *it_b);
        assert(inserted_a == inserted_b);
    }
};

} // namespace stk::test::set
