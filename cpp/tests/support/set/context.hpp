#pragma once

#include "tests/support/value_generator.hpp"
#include "tests/support/set/naive.hpp"

namespace stk::test::set {

template <class Key>
struct set_context {
    random_generator rng;
    value_generator<Key> key_gen;
    explicit set_context(std::uint64_t seed) : rng(seed) {}
};

template <class Actual, class Expected>
struct set_state {
    const Actual& actual;
    set_state(const Actual& a, const Expected&) : actual(a) {}
};

template <class Actual, class Expected>
struct persistent_set_state {
    const std::vector<Actual>& actual;
    const std::vector<Expected>& expected;
    std::int64_t time;
    
    persistent_set_state(const std::vector<Actual>& a, const std::vector<Expected>& b, std::int64_t t)
        : actual(a), expected(b), time(t) {}
    set_state<Actual, Expected> make_non_persistent() const { return set_state(actual[time], expected[time]); }
};

} // namespace stk::test::set
