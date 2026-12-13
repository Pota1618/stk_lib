#pragma once

#include <concepts>

namespace stk {

template <class M>
concept monoid_concept = requires (typename M::value_type value_type) {
	typename M::value_type;
	{ M::e() } -> std::same_as<decltype(value_type)>;
	{ M::op(value_type, value_type) } -> std::same_as<decltype(value_type)>;
};

template <class M>
concept group_concept = monoid_concept<M> && requires (typename M::value_type value_type) {
	{ M::inv(value_type) } -> std::same_as<decltype(value_type)>;
};

template <class M>
concept commutative_concept = requires {
	{ M::commutative } -> std::convertible_to<bool>;
} && M::commutative;

template <class M>
concept commutative_monoid_concept = commutative_concept<M> && monoid_concept<M>;

template <class M>
concept commutative_group = commutative_concept<M> && group_concept<M>;

template <class MM>
concept map_monoid_concept = monoid_concept<typename MM::data_monoid> && monoid_concept<typename MM::lazy_monoid> && 
requires(typename MM::data_monoid::value_type x, typename MM::lazy_monoid::value_type f) {
	// The mapping function defines how the LazyMonoid acts on the DataMonoid
	{ MM::mapping(f, x) } -> std::same_as<decltype(x)>;
    { MM::power(f, std::declval<int>()) } -> std::same_as<decltype(f)>;
};

}