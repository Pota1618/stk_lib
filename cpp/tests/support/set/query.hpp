#pragma once

#include "tests/support/persistent_query.hpp"

namespace stk::test::set {

template <class T, bool Persistent = false>
struct query_insert {
    T key;
    
    using query_type = query_insert<T, Persistent>;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // insert existing elements
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx) };
        }
        else {
            // insert random value
            return query_type{ .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto [it_a, inserted_a] = actual.insert(key);
        auto [it_b, inserted_b] = expected.insert(key);
        assert(*it_a == *it_b);
        assert(inserted_a == inserted_b);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto [new_a, res_a] = actual.insert(key);
        auto new_b = expected;
        auto res_b = new_b.insert(key);
        assert(res_a == res_b.second);
        return std::make_pair(new_a, new_b);
    }
};

template <class T, bool Persistent = false>
struct query_insert_multi {
    T key;
    
    using query_type = query_insert_multi<T, Persistent>;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // insert existing elements
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx) };
        }
        else {
            // insert random value
            return query_type{ .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto it_a = actual.insert(key);
        auto it_b = expected.insert(key);
        assert(*it_a == *it_b);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto new_a = actual.insert(key);
        auto new_b = expected;
        new_b.insert(key);
        return std::make_pair(new_a, new_b);
    }
};

template <class T, bool Persistent = false>
struct query_erase {
    T key;
    
    using query_type = query_erase;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // erase existing elements
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx) };
        }
        else {
            // erase random value
            return query_type{ .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto cnt_a = actual.erase(key);
        auto cnt_b = expected.erase(key);
        assert(cnt_a == cnt_b);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto [new_a, cnt_a] = actual.erase(key);
        auto new_b = expected;
        auto cnt_b = new_b.erase(key);
        assert(cnt_a == cnt_b);
        return std::make_pair(new_a, new_b);
    }
};

// value range prod, not index based prod
template <class T>
struct query_prod {
    T lx, rx;
    
    using query_type = query_prod;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State&) {
        auto l = context.key_gen(context.rng);
        auto r = context.key_gen(context.rng);
        if(l > r) std::swap(l, r);
        return query_type{ l, r };
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto res_a = actual.prod(lx, rx);
        auto res_b = Context::key_monoid::e();
        {
            auto it_r = expected.lower_bound(rx);
            for(auto it = expected.lower_bound(lx); it != it_r; ++it) {
                res_b = Context::key_monoid::op(*it, res_b);
            }
        }
        // std::cout << res_a << std::endl;
        assert(res_a == res_b);
    }
};

template <class Key>
using query_persistent_insert = persistent_query<query_insert<Key, true>>;

template <class Key>
using query_persistent_insert_multi = persistent_query<query_insert_multi<Key, true>>;


template <class Key>
using query_persistent_erase = persistent_query<query_erase<Key, true>>;

template <class Key>
using query_persistent_prod = persistent_query<query_prod<Key>>;

} // namespace stk::test::set
