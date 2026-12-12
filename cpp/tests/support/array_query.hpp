#pragma once

#include "stk/Math/AlgebraicStructureConcepts.hpp"
#include "query_generator.hpp"

namespace stk::test {

// array queries
template <class T>
struct query_insert { 
	std::int64_t pos; T val;
	
	using query_type = query_insert<T>;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			context.rng.integer(0ll, state.size + 1),
			context.key_gen(context.rng)
		};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute insert\n";
		context.cnt["insert"] += 1;
    	actual.insert(pos, val);
    	expected.insert(pos, val);
	}
};

struct query_erase { 
	std::int64_t pos;
	
	using query_type = query_erase;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{context.rng.integer(0ll, state.size)};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute erase\n";
		context.cnt["erase"] += 1;
		actual.erase(pos);
		expected.erase(pos);
	}
};

struct query_get { 
	std::int64_t pos;
	
	using query_type = query_get;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{context.rng.integer(0ll, state.size)};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute get\n";
		context.cnt["get"] += 1;
		auto a = actual.get(pos);
		auto b = expected.get(pos);
		assert(a == b);
	}
};

template <class T>
struct query_set { 
	std::int64_t pos; T val;
	
	using query_type = query_set<T>;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			context.rng.integer(0ll, state.size),
			context.key_gen(context.rng)
		};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute set\n";
		context.cnt["set"] += 1;
		actual.set(pos, val);
		expected.set(pos, val);
	}
};

struct query_prod {
	std::int64_t l, r;
	
	using query_type = query_prod;
	
	template <class State>
	static bool available(const State& state) { return state.size > 0; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute prod\n";
		context.cnt["prod"] += 1;
		auto res_a = actual.prod(l, r);
		typename Context::data_monoid::value_type res_b = Context::data_monoid::e();
		for(auto i = l; i < r; ++i) {
			res_b = Context::data_monoid::op(expected.get(i), res_b);
		}
		assert(res_a == res_b);
	}
};

template <class Lazy>
struct query_apply {
	std::int64_t l, r; Lazy f;
	
	using query_type = query_apply<Lazy>;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r, context.lazy_gen(context.rng)};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		// std::cout << "execute apply\n";
		context.cnt["apply"] += 1;
		actual.apply(l, r, f);
		for(auto i = l; i < r; ++i) {
			expected.set(i, Context::map_monoid::mapping(f, expected.get(i)));
		}
	}
};

} // namespace stk::test
