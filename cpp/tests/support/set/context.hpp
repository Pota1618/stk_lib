#pragma once

#include "tests/support/value_generator.hpp"

namespace stk::test::set {

struct set_state {
    template <class Actual, class Expected>
    set_state(const Actual&, const Expected&) {}
};

template <class Key>
struct set_context {
    random_generator rng;
    value_generator<Key> key_gen;
    explicit set_context(std::uint64_t seed) : rng(seed) {}
};

} // namespace stk::test::set
