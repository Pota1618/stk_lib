#pragma once

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "tests/support/value_generator.hpp"

#include <map>

namespace stk::test {
	
template <class Key>
struct array_test_context {
	random_generator rng;
	value_generator<Key> key_gen;
	std::map<std::string, int> cnt;
	array_test_context(std::uint64_t seed) : rng(seed) {}
};

struct array_test_state {
	std::int64_t size;
};

template <MapMonoid MM>
struct lazy_array_test_context : array_test_context<typename MM::data_monoid::value_type> {
	using map_monoid = MM;
	using data_monoid = MM::data_monoid;
	using lazy_monoid = MM::lazy_monoid;
	using key_type = MM::data_monoid::value_type;
	using lazy_type = MM::lazy_monoid::value_type;
	value_generator<lazy_type> lazy_gen;
	lazy_array_test_context(std::uint64_t seed) : array_test_context<key_type>(seed) {}
};

struct persistent_array_state {
	
};

} // namespace stk::test
