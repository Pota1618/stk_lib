# Query Generator

クエリ生成のフレームワークと、その使い方を示す。

主に、`Query Data Struct`, `Query Generator`, `execute` の三つをクエリごとに実装すればよい。

```mermaid
graph LR;
	Q0[Query Data Struct] --> qg0
	qg0[Query Generator] --> vqg[Variant Query Generator]
	Actual --> exe[execute]
	Expected --> exe
	Context --> vqg
	State --> vqg
	vqg --> qv[Query Variant]
	qv --> exe
	vg[Value Generator] --> Context
	rg[Random Generator] --> Context
```

## 1. クエリ型の定義
処理したいクエリに応じて、必要なデータを持った単純な struct を作ればよい。型に対する演算など制約は、`execute()` 側で `Context` をテンプレート引数として受け取ることで解決するため、ここでは必要ない。

```cpp
template <class Lazy>
struct query_apply { 
	std::int64_t l, r; 
	Lazy f;
};
```

## 2. クエリ生成機
`query_generator` クラスを、クエリの型で特殊化する。

実装は、以下のコンセプトを満たせばよい。`available()` はクエリをランダム生成する際に、現在の状態 `state` をもとに実行可能かどうかを評価する。

`generate()` で実際のクエリ型を生成する。`context` に用意された `value_generator` などを利用してクエリを生成する。

```cpp
template <class Generator, class Context, class State>
concept query_generator_concept = requires(Context& context, const State& state) {
    { Generator::available(state) } -> std::convertible_to<bool>;
    { Generator::generate(context, state) } -> std::convertible_to<typename Generator::query_type>;
};
```

```cpp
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
```

## 3. 実行
`execute()` を特殊化する。`Actual`, `Expected` にはそれぞれテスト用に扱うデータすべてをそのまま渡す。永続化で配列になっている場合などもそれをすべて渡す。

```cpp
template <class Actual, class Expected, class Context, class Lazy>
void execute(Actual& actual, Expected& expected, const query_apply<Lazy>& q) {
	// std::cout << "execute apply\n";
	actual.apply(q.l, q.r, q.f);
	for(auto i = q.l; i < q.r; ++i) {
		expected.set(i, Context::map_monoid::mapping(q.f, expected.get(i)));
	}
}
```

## 4. Variant Query Generator について

`variant_query_generator<>` はクエリの構造体をそのまま可変長テンプレート引数として受け取る。

```cpp
using query_generator_type = variant_query_generator<
	query_insert<T>, 
	query_erase, 
	query_set<T>, 
	query_get
>;
```

`generate()` では以下のような処理をしている。テンプレートは構造体しか受け取らないため、ここでコンセプトを満たす `query_generator` クラスが存在しているかをチェックしている。

```cpp
template <class Context, class State>
static query_type generate(Context& context, const State& state) 
requires (query_generator_concept<query_generator<Queries>, Context, State> && ...) 
{
	// 1. 現在の state で利用可能なクエリについて、それらを生成する関数のポインタのリストを作成
	// 2. context の乱数生成機を用いてランダムにひとつのクエリを生成
}
```

## 5. テストコードの例

以下は基本的な配列に対するクエリをテストする。`naive_array<T>` は、`std::vector<T>` のラッパーである。クエリをテストしたい実装と同じ方法で手軽に呼び出せるようにしたものである。

`execute()` に実装した通りの方法で実行できるような配列であれば、型を問わずテストが行える。

```cpp
template <class Array>
void test_random_array_operations(const int N, const std::uint64_t seed) {
	using T = Array::key_type;
	using Context = array_test_context<T>;
	
	Array A;
	naive_array<T> B;
	
	Context context(seed);
	for(int i = 0; i < N; ++i) {
		query_insert q{i, context.key_gen(context.rng)};
		execute<Array, naive_array<T>, Context>(A, B, q);
	}
	
	using query_generator_type = variant_query_generator<
		query_insert<T>, 
		query_erase, 
		query_set<T>, 
		query_get
	>;

	// variant_query_generator も一応コンセプトをみたすよう実装している
	static_assert(
		query_generator_concept<
			query_generator_type,
			array_test_context<T>,
			array_test_state
		>
	);
	
	query_generator_type qgen;
	
	for(int i = 0; i < 10000; ++i) {
		array_test_state state{A.size()};
		auto query = qgen.generate(context, state);
		std::visit([&](const auto& q) {
			execute<Array, naive_array<T>, Context>(A, B, q);
		}, query);
	}
	
	std::cout << "OK\n";
}
```
