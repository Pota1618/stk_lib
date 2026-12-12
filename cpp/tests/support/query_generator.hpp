#pragma once

#include <concepts>
#include <variant>
#include <cassert>

namespace stk::test {

template <class Generator, class Context, class State>
concept query_generator_concept = requires(Context& context, const State& state) {
    { Generator::available(state) } -> std::convertible_to<bool>;
    { Generator::generate(context, state) } -> std::convertible_to<typename Generator::query_type>;
};

template <class Query>
struct query_generator {
	template <class State>
	static bool available(const State&);

	template <class Context, class State>
	static auto generate(Context&, const State&);
};

template <class... Queries>
class variant_query_generator {
public:
	using query_type = std::variant<Queries...>;
	static constexpr std::size_t size = std::variant_size_v<query_type>;
	static_assert(size > 0);
	// query_type を返すような関数のポインタ
public:
	template <class State>
	static available(const State& state) {
		int count = 0;
		(
			[&] { count += (int)query_generator<Queries>::available(state); }(),
			...
		);
		return count > 0;
	}

	template <class Context, class State>
	static query_type generate(Context& context, const State& state) 
	requires (query_generator_concept<query_generator<Queries>, Context, State> && ...)
	{
		using generator_type = query_type (*)(Context&, const State&);
		std::vector<generator_type> candidates;
		// (expression, ...) で可変テンプレート引数を展開している
		(
			[&] {
				if (query_generator<Queries>::available(state)) {
					candidates.emplace_back(
						// クエリを生成する関数のポインタを push
						+[](Context& context, const State& state) -> query_type {
							return query_generator<Queries>::generate(context, state);
						}
					);
				}
			}(), // ラムダ式を () で即実行
			... // 展開
		);
		
		assert(!candidates.empty());

        std::size_t i = context.rng.integer(0ull, candidates.size());
        return candidates[i](context, state);
	}
};

} // namespace stk::test
