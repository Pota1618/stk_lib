#pragma once

#include "tests/support/random.hpp"
#include "stk/Math/ModInt.hpp"

// gen(rng) で生成できるよう統一する

namespace stk::test {
	
template <typename T>
struct value_generator {
	T l, r;
	value_generator() : l(std::numeric_limits<T>::min()), r(std::numeric_limits<T>::max()) {}
	T operator()(random_generator& rng) const {
		return rng.integer<T>(l, r);
	}
};

template <>
struct value_generator<ModInt998244353> {
	using value_type = ModInt998244353;
	int64_t l, r;
	value_type operator()(random_generator& rng) const {
		return value_type::raw(rng.integer<std::int64_t>(0, value_type::mod()));
	}
};

template <typename T0, typename T1>
struct value_generator<std::pair<T0, T1>> {
	using value_type = std::pair<T0, T1>;
	value_generator<T0> gen0;
	value_generator<T1> gen1;
	
	value_generator() : gen0(), gen1() {}
	value_generator(T0 l0, T0 r0, T1 l1, T1 r1) : gen0{l0, r0}, gen1{l1, r1} {}
	
	value_type operator()(random_generator& rng) const {
		return std::make_pair(gen0(rng), gen1(rng));
	}
};

}; // namespace std::test
