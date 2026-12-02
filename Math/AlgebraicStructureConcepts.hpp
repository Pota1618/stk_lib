#pragma once

#include <concepts>

template <class M>
concept Monoid = requires (typename M::value_type value_type) {
	typename M::value_type;
	{ M::e() } -> std::same_as<decltype(value_type)>;
	{ M::op(value_type, value_type) } -> std::same_as<decltype(value_type)>;
};

template <class M>
concept Group = Monoid<M> && requires (typename M::value_type value_type) {
	{ M::inv(value_type) } -> std::same_as<decltype(value_type)>;
};

template <class M>
concept Commutative = requires {
	{ M::commutative } -> std::convertible_to<bool>;
} && M::commutative;

template <class M>
concept CommutativeMonoid = Commutative<M> && Monoid<M>;

template <class M>
concept CommutativeGroup = Commutative<M> && Group<M>;

template <class MM>
concept MapMonoid = Monoid<typename MM::data_monoid> && Monoid<typename MM::lazy_monoid> && 
requires(typename MM::data_monoid::value_type x, typename MM::lazy_monoid::value_type f) {
	// The mapping function defines how the LazyMonoid acts on the DataMonoid
	{ MM::mapping(f, x) } -> std::same_as<decltype(x)>;
    { MM::power(f, std::declval<int>()) } -> std::same_as<decltype(f)>;
};
