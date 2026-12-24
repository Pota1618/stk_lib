#pragma once

#include <cstdint>
#include <vector>

namespace stk::test::array {

// array queries
template <class T, bool Persistent>
struct query_insert { 
	std::int64_t pos; T val;
	
	using query_type = query_insert<T, Persistent>;
	static constexpr bool is_persistent = Persistent;
	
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
	
	template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context& context) const 
	requires is_persistent {
		context.cnt["persistent insert"] += 1;
		auto a = actual.insert(pos, val);
		Expected b = expected;
		b.insert(pos, val);
		assert(a.size() == (int64_t)b.size());
		return std::make_pair(a, b);
	}
};

template <bool Persistent>
struct query_erase { 
	std::int64_t pos;
	
	using query_type = query_erase<Persistent>;
	static constexpr bool is_persistent = Persistent;
	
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
	
	template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context& context) const 
	requires is_persistent {
		context.cnt["persistent erase"] += 1;
		Expected dup = expected;
		dup.erase(pos);
		return std::make_pair(actual.erase(pos), dup);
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

template <class T, bool Persistent>
struct query_set { 
	std::int64_t pos; T val;
	
	using query_type = query_set<T, Persistent>;
	static constexpr bool is_persistent = Persistent;
	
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
	
	template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context& context) const 
	requires is_persistent {
		context.cnt["persistent set"] += 1;
		Expected dup = expected;
		dup.set(pos, val);
		return std::make_pair(actual.set(pos, val), dup);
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
		typename Context::key_monoid::value_type res_b = Context::key_monoid::e();
		for(auto i = l; i < r; ++i) {
			res_b = Context::key_monoid::op(expected.get(i), res_b);
		}
		assert(res_a == res_b);
	}
};

template <class Lazy, bool Persistent>
struct query_apply {
	std::int64_t l, r; Lazy f;
	
	using query_type = query_apply<Lazy, Persistent>;
	static constexpr bool is_persistent = Persistent;
	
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
	
	template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context& context) const 
	requires is_persistent {
		context.cnt["persistent apply"] += 1;
		Expected dup = expected;
		for(auto i = l; i < r; ++i) {
			dup.set(i, Context::map_monoid::mapping(f, dup.get(i)));
		}
		return std::make_pair(actual.apply(l, r, f), dup);
	}
};

template <bool Persistent>
struct query_reverse {
	std::int64_t l, r;
	
	using query_type = query_reverse<Persistent>;
	static constexpr bool is_persistent = Persistent;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		context.cnt["reverse"] += 1;
		actual.reverse(l, r);
		expected.reverse(l, r);
	}
	
	template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context& context) const 
	requires is_persistent {
		context.cnt["persistent reverse"] += 1;
		Expected dup = expected;
		dup.reverse(l, r);
		return std::make_pair(actual.reverse(l, r), dup);
	}
};

struct query_split {
	std::int64_t time;
	std::int64_t pos;
	
	using query_type = query_split;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			state.time,
			context.rng.integer((std::int64_t)0, (std::int64_t)state.expected[state.time].size() + 1)
		};
	}
	
	template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const {
		context.cnt["persistent split"] += 1;
		const auto& A = actual[time];
		const auto& B = expected[time];
		
		auto [a0, a1] = A.split(pos);
		auto [b0, b1] = B.split(pos);
		
		actual.emplace_back(a0);
		actual.emplace_back(a1);
		expected.emplace_back(b0);
		expected.emplace_back(b1);
	}
};

struct query_slice {
	std::int64_t time;
	std::int64_t l, r;
	
	using query_type = query_slice;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.actual[state.time].size());
		return query_type{ state.time, l, r };
	}
	
	template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const {
		context.cnt["persistent slice"] += 1;
		const auto& A = actual[time];
		const auto& B = expected[time];
		
		auto a0 = A.slice(l, r);
		auto b0 = B.slice(l, r);
		
		assert(a0.size() == (std::int64_t)b0.size());
		
		actual.emplace_back(a0);
		expected.emplace_back(b0);
	}
};

struct query_replace {
	std::int64_t time, time2;
	std::int64_t l, r;
	
	using query_type = query_replace;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.actual[state.time].size());
		auto time2 = context.rng.integer((std::int64_t)0, state.history_size);
		return query_type{ state.time, time2, l, r };
	}
	
	template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const {
		context.cnt["persistent replace"] += 1;
		const auto& A = actual[time];
		const auto& B = expected[time];
		
		if(B.size() >= 5000 || expected[time2].size() >= 5000) return;
		
		auto a0 = A.replace(l, r, actual[time2]);
		auto b0 = B.replace(l, r, expected[time2]);
		
		assert(a0.size() == (std::int64_t)b0.size());
		
		actual.emplace_back(a0);
		expected.emplace_back(b0);
	}
};

} // namespace stk::test::array
