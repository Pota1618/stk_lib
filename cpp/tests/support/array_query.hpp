#pragma once

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "query_generator.hpp"

namespace stk::test {

// array queries
template <class T>
struct query_insert { std::int64_t pos; T val; };
struct query_erase { std::int64_t pos; };
struct query_get { std::int64_t pos; };
template <class T>
struct query_set { std::int64_t pos; T val; };
struct query_prod { std::int64_t l, r; };
template <class Lazy>
struct query_apply { std::int64_t l, r; Lazy f; };

template <class Key>
struct query_generator<query_insert<Key>> {
	using query_type = query_insert<Key>;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			context.rng.integer(0ll, state.size + 1),
			context.key_gen(context.rng)
		};
	}
};

template <>
struct query_generator<query_erase> {
	using query_type = query_erase;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{context.rng.integer(0ll, state.size)};
	}
};

template <>
struct query_generator<query_get> {
	using query_type = query_get;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{context.rng.integer(0ll, state.size)};
	}
};

template <class Key>
struct query_generator<query_set<Key>> {
	using query_type = query_set<Key>;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			context.rng.integer(0ll, state.size),
			context.key_gen(context.rng)
		};
	}
};

template <>
struct query_generator<query_prod> {
	using query_type = query_prod;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r};
	}
};

template <class Lazy>
struct query_generator<query_apply<Lazy>> {
	using query_type = query_apply<Lazy>;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r, context.lazy_gen(context.rng)};
	}
};

template <class Actual, class Expected, class Context, class T>
void execute(Actual& actual, Expected& expected, const query_insert<T>& q) {
	// std::cout << "execute insert\n";
    actual.insert(q.pos, q.val);
    expected.insert(q.pos, q.val);
}

template <class Actual, class Expected, class Context>
void execute(Actual& actual, Expected& expected, const query_erase& q) {
	// std::cout << "execute erase\n";
	actual.erase(q.pos);
	expected.erase(q.pos);
}

template <class Actual, class Expected, class Context>
void execute(Actual& actual, Expected& expected, const query_get& q) {
	// std::cout << "execute get\n";
	auto a = actual.get(q.pos);
	auto b = expected.get(q.pos);
	assert(a == b);
}

template <class Actual, class Expected, class Context, class T>
void execute(Actual& actual, Expected& expected, const query_set<T>& q) {
	// std::cout << "execute set\n";
    actual.set(q.pos, q.val);
    expected.set(q.pos, q.val);
}

template <class Actual, class Expected, class Context>
void execute(Actual& actual, Expected& expected, const query_prod& q) {
	// std::cout << "execute apply\n";
	auto res_a = actual.prod(q.l, q.r);
	typename Context::data_monoid::value_type res_b = Context::data_monoid::e();
	for(auto i = q.l; i < q.r; ++i) {
		res_b = Context::data_monoid::op(expected.get(i), res_b);
	}
	assert(res_a == res_b);
}

template <class Actual, class Expected, class Context, class Lazy>
void execute(Actual& actual, Expected& expected, const query_apply<Lazy>& q) {
	// std::cout << "execute apply\n";
	actual.apply(q.l, q.r, q.f);
	for(auto i = q.l; i < q.r; ++i) {
		expected.set(i, Context::map_monoid::mapping(q.f, expected.get(i)));
	}
}

} // namespace stk::test
