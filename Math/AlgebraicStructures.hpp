#pragma once

#include <utility>
#include <cmath>
#include <string>
#include <cstdint>
#include <numeric>

#include "AlgebraicStructureConcepts.hpp"

template <typename T = int64_t>
struct AddMonoid {
	using value_type = T;
	static constexpr bool commutative = true;
	static T e() { return 0; }
	static T op(T a, T b) { return a + b; }
};

template<typename T = int64_t>
struct AddGroup : AddMonoid<T> {
	static T inv(T a) { return -a; }
};

template <typename T = int64_t>
struct MulMonoid {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return 1; }
	static T op(T a, T b) { return a * b; }
};

template <typename T = int64_t>
struct Min {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return std::numeric_limits<T>::max(); }
	static T op(T a, T b) { return std::min(a, b); }
};

template <typename T = int64_t>
struct MaxMonoid {
	using value_type = T;
	// static constexpr bool commutative = true;
	static T e() { return std::numeric_limits<T>::min(); }
	static T op(T a, T b) { return std::max(a, b); }
};

struct StringConcatMonoid {
	using value_type = std::string;
	static value_type e() { return ""; }
	static value_type op(const value_type& a, const value_type& b) { return a + b; }
};

template <typename T>
struct AffineMonoid {
	using value_type = std::pair<T, T>;
	static value_type e() { return std::make_pair(T(1), T(0)); }
	static value_type op(const value_type& g, const value_type& f) {
		return std::make_pair(
			f.first * g.first, 
			g.first * f.second + g.second
		);
	}
};

template<Monoid M1, Monoid M2>
struct ProductMonoid {
	using value_type = std::pair<
		typename M1::value_type,
		typename M2::value_type
	>;
	static constexpr bool commutative = CommutativeMonoid<M1> && CommutativeMonoid<M2>;
	
	using T = value_type;
	static T e() { return std::make_pair(M1::e(), M2::e()); }
	static T op(const T& a, const T& b) {
		return std::make_pair(
			M1::op(b.first, a.first),
			M2::op(b.second, a.second)
		);
	}
};

template <typename T>
struct RangeAffineRangeSum {
	using data_monoid = AddMonoid<T>;
	using lazy_monoid = AffineMonoid<T>;
	static data_monoid::value_type mapping(const lazy_monoid::value_type& f, const data_monoid::value_type& x) {
		return (f.first * x + f.second);
	}
	static lazy_monoid::value_type power(const lazy_monoid::value_type& f, int p) {
		return std::make_pair(f.first, (f.second * p));
	}
};

template <typename T>
struct RangeSetRangeComposite {
	struct SetMonoid {
		using value_type = std::pair<T, T>;
		static value_type e() { return std::make_pair(T(0), T(0)); }
		static value_type op(const value_type& a, const value_type& b) { return (a.first == 0 ? b : a); }
	};
	
	using data_monoid = AffineMonoid<T>;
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
