#pragma once

#include <utility>
#include <cmath>
#include <string>
#include <cstdint>
#include <numeric>

#include "algebraic_structure_concepts.hpp"

namespace stk {

template <typename T = int64_t>
struct add_monoid {
	using value_type = T;
	static constexpr bool commutative = true;
	static T e() { return 0; }
	static T op(T a, T b) { return a + b; }
};

template<typename T = int64_t>
struct add_group : add_monoid<T> {
	static T inv(T a) { return -a; }
};

template <typename T = int64_t>
struct multiply_monoid {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return 1; }
	static T op(T a, T b) { return a * b; }
};

template <typename T = int64_t>
struct min_monoid {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return std::numeric_limits<T>::max(); }
	static T op(T a, T b) { return std::min(a, b); }
};

template <typename T = int64_t>
struct max_monoid {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return std::numeric_limits<T>::min(); }
	static T op(T a, T b) { return std::max(a, b); }
};

struct string_concat_monoid {
	using value_type = std::string;
	static value_type e() { return ""; }
	static value_type op(const value_type& a, const value_type& b) { return a + b; }
};

template <typename T>
struct affine_monoid {
	using value_type = std::pair<T, T>;
	static value_type e() { return std::make_pair(T(1), T(0)); }
	static value_type op(const value_type& g, const value_type& f) {
		return std::make_pair(
			f.first * g.first, 
			g.first * f.second + g.second
		);
	}
};

template<monoid_concept M1, monoid_concept M2>
struct product_monoid {
	using first_type = M1;
	using second_type = M2;
	using value_type = std::pair<
		typename M1::value_type,
		typename M2::value_type
	>;
	static constexpr bool commutative = commutative_monoid_concept<M1> && commutative_monoid_concept<M2>;
	
	using T = value_type;
	static T e() { return std::make_pair(M1::e(), M2::e()); }
	static T op(const T& a, const T& b) {
		return std::make_pair(
			M1::op(a.first, b.first),
			M2::op(a.second, b.second)
		);
	}
};


template<map_monoid_concept M1, map_monoid_concept M2>
struct product_map_monoid {
	using first_type = M1;
	using second_type = M2;
	using data_monoid = product_monoid<typename M1::data_monoid, typename M2::data_monoid>;
	using lazy_monoid = product_monoid<typename M1::lazy_monoid, typename M2::lazy_monoid>;
	
	static data_monoid::value_type mapping(const lazy_monoid::value_type& f, const data_monoid::value_type& x) {
		return std::make_pair(
			M1::mapping(f.first, x.first),
			M2::mapping(f.second, x.second)
		);
	}
	
	static lazy_monoid::value_type power(const lazy_monoid::value_type& f, int p) {
		return std::make_pair(
			M1::power(f.first, p),
			M2::power(f.second, p)
		);
	}
};

template <typename T>
struct range_affine_range_sum {
	using data_monoid = add_monoid<T>;
	using lazy_monoid = affine_monoid<T>;
	static data_monoid::value_type mapping(const lazy_monoid::value_type& f, const data_monoid::value_type& x) {
		return (f.first * x + f.second);
	}
	static lazy_monoid::value_type power(const lazy_monoid::value_type& f, int p) {
		return std::make_pair(f.first, (f.second * p));
	}
};

template <typename T>
struct range_set_range_composite {
	struct SetMonoid {
		using value_type = std::pair<T, T>;
		static value_type e() { return std::make_pair(T(0), T(0)); }
		static value_type op(const value_type& a, const value_type& b) { return (a.first == 0 ? b : a); }
	};
	
	using data_monoid = affine_monoid<T>;
	using lazy_monoid = SetMonoid;
	static data_monoid::value_type mapping(const lazy_monoid::value_type& f, const data_monoid::value_type& x) {
		return f.first == 0 ? x : f;
	}
	static lazy_monoid::value_type power(lazy_monoid::value_type f, int p) {
		if (f == lazy_monoid::e()) return f;
		typename lazy_monoid::value_type res = data_monoid::e();
		while (p) {
			if (p & 1) res = data_monoid::op(res, f);
			f = data_monoid::op(f, f);
			p >>= 1;
		}
		return res;
	}
};

} // namespace stk
