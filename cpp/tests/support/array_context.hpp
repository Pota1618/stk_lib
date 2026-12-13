#pragma once

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "tests/support/value_generator.hpp"

#include <map>

namespace stk::test {
	
template <class Key>
struct array_context {
	random_generator rng;
	value_generator<Key> key_gen;
	std::map<std::string, int> cnt;
	array_context(std::uint64_t seed) : rng(seed) {}
};

struct array_test_state {
	std::int64_t size;
};

template <class Actual, class Expected>
struct persistent_array_state {
    const std::vector<Actual>& actual;
    const std::vector<Expected>& expected;
	std::int64_t history_size;
    std::int64_t time;
};

template <MapMonoid MM>
struct lazy_array_test_context : public array_context<typename MM::data_monoid::value_type> {
	using map_monoid = MM;
	using data_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	value_generator<lazy_type> lazy_gen;
	lazy_array_test_context(std::uint64_t seed) : array_context<key_type>(seed) {}
};

} // namespace stk::test
