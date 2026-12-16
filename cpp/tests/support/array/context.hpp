#pragma once

#include "stk/math/algebraic_structure_concepts.hpp"
#include "tests/support/value_generator.hpp"

#include <map>

namespace stk::test::array {
	
template <class Key>
struct array_context {
	random_generator rng;
	value_generator<Key> key_gen;
	std::map<std::string, int> cnt;
	array_context(std::uint64_t seed) : rng(seed) {}
};

template <monoid_concept M>
struct foldable_array_context : public array_context<typename M::value_type> {
	using key_monoid = M;
	foldable_array_context(std::uint64_t seed) : array_context<typename M::value_type>(seed) {}
};

template <map_monoid_concept MM>
struct lazy_array_context : public foldable_array_context<typename MM::data_monoid> {
	using map_monoid = MM;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	value_generator<lazy_type> lazy_gen;
	lazy_array_context(std::uint64_t seed) : foldable_array_context<typename MM::data_monoid>(seed) {}
};

struct array_state {
	std::int64_t size;
	template <class Actual, class Expected>
	array_state(const Actual&, const Expected& expected) : size((std::int64_t)expected.size()) {}
};

template <class Actual, class Expected>
struct persistent_array_state {
    const std::vector<Actual>& actual;
    const std::vector<Expected>& expected;
	std::int64_t history_size;
    std::int64_t time;
	
	persistent_array_state(const std::vector<Actual>& a, const std::vector<Expected>& b, std::int64_t t) 
		: actual(a), expected(b), history_size((std::int64_t)b.size()), time(t) {}
	array_state make_non_persistent() const { return array_state(actual[time], expected[time]); }
};

} // namespace stk::test::array
