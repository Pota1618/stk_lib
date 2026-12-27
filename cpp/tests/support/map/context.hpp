#pragma once

#include "tests/support/value_generator.hpp"

namespace stk::test::map {

template <class Key, class Value>
struct map_context {
    random_generator rng;
    value_generator<Key> key_gen;
    value_generator<Value> value_gen;
    explicit map_context(std::uint64_t seed) : rng(seed) {}
};

template <class Key, class Value, class ValueMonoid>
struct foldable_map_context : public map_context<Key, Value> {
    using base_type = map_context<Key, Value>;
    using monoid_type = ValueMonoid;
    explicit foldable_map_context(std::uint64_t seed) : base_type(seed) {}
};

template <class Key, class Value, class ValueMapMonoid>
struct lazy_map_context : public foldable_map_context<Key, Value, typename ValueMapMonoid::data_monoid> {
    using base_type = foldable_map_context<Key, Value, typename ValueMapMonoid::data_monoid>;
    using map_monoid_type = ValueMapMonoid;
    using monoid_type = ValueMapMonoid::data_monoid;
    value_generator<typename map_monoid_type::lazy_monoid::value_type> lazy_gen;
    explicit lazy_map_context(std::uint64_t seed) : base_type(seed) {}
};

template <class Actual, class Expected>
struct map_state {
    const Actual& actual;
    map_state(const Actual& a, const Expected&) : actual(a) {}
};

template <class Actual, class Expected>
struct persistent_map_state {
    const std::vector<Actual>& actual;
    const std::vector<Expected>& expected;
    std::int64_t time;
    
    persistent_map_state(const std::vector<Actual>& a, const std::vector<Expected>& b, std::int64_t t)
        : actual(a), expected(b), time(t) {}
    map_state<Actual, Expected> make_non_persistent() const { return map_state(actual[time], expected[time]); }
};

} // namespace stk::test::set
