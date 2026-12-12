#pragma once

#include <concepts>
#include <variant>
#include <cassert>

namespace stk::test {

template <class Query, class Context, class State>
concept query_concept = requires(Context& context, const State& state) {
    { Query::available(state) } -> std::convertible_to<bool>;
    { Query::generate(context, state) } -> std::convertible_to<Query>;
};

template <class... Queries>
class variant_query {
public:
	using query_type = std::variant<Queries...>;
	static constexpr std::size_t size = std::variant_size_v<query_type>;
	static_assert(size > 0);
	
	query_type query;
public:
	template <class State>
	static bool available(const State& state) {
		int count = 0;
		(
			[&] { count += (int)Queries::available(state); }(),
			...
		);
		return count > 0;
	}

	template <class Context, class State>
	static variant_query generate(Context& context, const State& state) 
	requires (query_concept<Queries, Context, State> && ...)
	{
		using generator_type = query_type (*)(Context&, const State&);
		std::vector<generator_type> candidates;
		// (expression, ...) で可変テンプレート引数を展開している
		(
			[&] {
				if (Queries::available(state)) {
					candidates.emplace_back(
						// クエリを生成する関数のポインタを push
						+[](Context& context, const State& state) -> query_type {
							return Queries::generate(context, state);
						}
					);
				}
			}(), // ラムダ式を () で即実行
			... // 展開
		);
		
		assert(!candidates.empty());

        std::size_t i = context.rng.integer(std::size_t(0), candidates.size());
        return variant_query(candidates[i](context, state));
	}
	
	template <class Actual, class Expected, class Context>
	void execute(Actual& actual, Expected& expected, Context& context) const {
		std::visit([&](const auto& q){
			q.execute(actual, expected, context);
		}, query);
	}
};

} // namespace stk::test
