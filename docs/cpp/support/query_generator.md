# Query Generator

クエリ生成のフレームワークと、その使い方を示す。

主に、`Context`, `State`, `Query Class` の三つを実装すればよい。

```mermaid
graph LR;
	Q0[Query Class 0] --> vqg[Variant Query]
	Q1[Query Class 1] --> vqg[Variant Query]
	Actual --> exe[execute]
	Expected --> exe
	Context --> g
	Context --> exe
	State --> g
	vqg --> g[generate]
	g --> exe
	vg[Value Generator] --> Context
	rg[Random Generator] --> Context
```

## クエリ型の定義

クエリ単位で個別に実装する。そのクエリに関する動作を一通り行えるようなクラスである。

1. 必要なデータ
2. `static bool available()`
3. `static query_type generate()`
4. `void execute()`

の四つを実装すればよい。

```cpp
template <class Lazy>
struct query_apply {

	// 必要なデータ。
	// 演算に関する情報などは Context が持つため不要
	std::int64_t l, r; Lazy f;
	
	using query_type = query_apply<Lazy>;
	
	// variant_query で、生成可能かどうかを判定するために使う
	template <class State>
	static bool available(const State&) { return true; }
	
	// 実際にクエリ情報を生成する
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r, context.lazy_gen(context.rng)};
	}
	
	// 今持っている情報でクエリを実行する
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
```

## Variant Query について

`variant_query<>` はクエリの構造体をそのまま可変長テンプレート引数として受け取る。

```cpp
using query_generator_type = variant_query<
	query_insert<T>, 
	query_erase, 
	query_set<T>, 
	query_get
>;
```

`generate()` では以下のような処理をしている。Context と State を受け取る関係で、ここでコンセプトに適合するかどうかをチェックしている。

```cpp
template <class Context, class State>
static variant_query generate(Context& context, const State& state) 
requires (query_concept<Queries, Context, State> && ...) 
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
		q.execute(A, B, context);
	}
	
	using query_generator_type = variant_query<
		query_insert<T>, 
		query_erase, 
		query_set<T>, 
		query_get
	>;

	// variant_query もコンセプトを満たすので、理論的には入れ子にもできる
	static_assert(
		query_concept<
			query_generator_type,
			array_test_context<T>,
			array_test_state
		>
	);
	
	query_generator_type qgen;
	
	for(int i = 0; i < 10000; ++i) {
		array_test_state state{A.size()};
		auto query = qgen.generate(context, state);
		query.execute(A, B, context);
	}
	
	for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}
```
