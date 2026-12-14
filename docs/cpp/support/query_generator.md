# Query Generator/Executor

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

## Context

テスト全体で必要なデータを持つ。乱数生成器や代数的構造などがこれに該当する。

```cpp:コンテキストの実装サンプル
template <class Key>
struct array_context {
	// 乱数生成器
	random_generator rng;

	// 配列に格納する値を生成するもの
	value_generator<Key> key_gen;

	// 各クエリが呼ばれた回数のカウント
	std::map<std::string, int> cnt;

	// コンストラクタはシードを受け取る
	array_context(std::uint64_t seed) : rng(seed) {}
};

template <monoid_concept M>
struct foldable_array_context : public array_context<typename M::value_type> {
	// 演算に必要な代数的構造
	using key_monoid = M;

	// コンストラクタはシードを受け取る
	foldable_array_context(std::uint64_t seed) : array_context<typename M::value_type>(seed) {}
};
```

## State

現在の状態を説明するために必要な情報を格納する。コンテキストがテスト全体の情報を持つのと対照的に、こちらはクエリごとに毎回生成する。クエリ生成や実行可能性を評価するために用いられる。

```cpp:ステートの実装サンプル
struct array_state {
	std::int64_t size;
};

template <class Actual, class Expected>
struct persistent_array_state {
    const std::vector<Actual>& actual;
    const std::vector<Expected>& expected;
	std::int64_t history_size;
    std::int64_t time;
};
```

## クエリ型の実装

クエリ単位で個別に実装する。そのクエリに関する動作を一通り行えるようなクラスである。

1. 必要なデータ
2. `static bool available()`
3. `static query_type generate()`
4. `void execute()`

の四つを実装すればよい。

```cpp
template <class Lazy>
struct query_apply {
	std::int64_t l, r; Lazy f;
	
	using query_type = query_apply<Lazy>;
	
	// 現在の状態から、このタイプのクエリが実行可能かどうかを評価する
	template <class State>
	static bool available(const State&) { return true; }
	
	// Context と State から、ランダムなクエリを生成する
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		auto [l, r] = context.rng.range(state.size);
		return query_type{l, r, context.lazy_gen(context.rng)};
	}
	
	// Actual (テストするデータ構造), Expected (愚直な実装) を受け取り、それぞれに処理をする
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

## 永続データ構造クエリの扱い

このライブラリの永続データ構造は、変更が加わると新しいデータ構造オブジェクトを返す仕様になっているため、テストではその履歴をすべて `std::vector` でため込むようになっている。

### 通常の実装

`execute()` は `std::vector` で受け取る仕様になっている。後ろに追加するなど、新しいデータ構造オブジェクトを適切に保存すればよい。

`state.time` は、数ある履歴の中からどれに注目しているかを指していると考えると良い。

```cpp
struct query_split {
	// 時刻に関する情報は State が持つため、Context のみから評価できるように値を保存しておく
	std::int64_t time;
	std::int64_t pos;
	
	using query_type = query_split;
	
	template <class State>
	static bool available(const State&) { return true; }
	
	// 時刻を State から受け取る
	template <class Context, class State>
	static auto generate(Context& context, const State& state) {
		return query_type{
			state.time,
			context.rng.integer((std::int64_t)0, (std::int64_t)state.expected[state.time].size() + 1)
		};
	}
	
	// Actual, Expected を std::vector で受け取り、新しく生成されたものを追加している。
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
```

### 既存のクエリを流用したい場合

`persistent_array_query` struct を使う。テンプレート引数に永続化したいクエリを入れることで、時間 t と `execute()` の引数の受け取り方のインターフェースを整えることができる。例えば新しいオブジェクトを返さない `query_get` などのクエリ構造体は `persistent_array_query<query_get>` とするだけで永続化が完了する。

```cpp
template <class Query>
struct persistent_array_query {
    std::int64_t t;
    Query q;
    
    persistent_array_query(std::int64_t t, Query q) : t(t), q(q) {}
    
	// ベースを流用する
    template <class State>
    static bool available(const State& state) { 
        return Query::available(create_array_state(state));
    }
    
	// ベースを流用する
    template <class Context, class State>
    static auto generate(Context& context, const State& state) {
        Query new_q = Query::generate(context, create_array_state(state));
        return persistent_array_query<Query>(state.time, new_q);
    }
    
	// 新しいデータ構造オブジェクトを返さない場合はこれが使われる
    template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const {
        q.execute(actual[t], expected[t], context);
    }
    
	// Query::is_persistent == true ならば新しいデータ構造オブジェクトを追加する
    template <class Actual, class Expected, class Context>
	void execute(std::vector<Actual>& actual, std::vector<Expected>& expected, Context& context) const 
    requires Query::is_persistent {
        auto [a, b] = q.execute(actual[t], expected[t], context);
        actual.emplace_back(a);
        expected.emplace_back(b);
    }
private:
    template <class State>
    inline static array_state create_array_state(const State& state) {
        return array_state{std::int64_t(state.expected[state.time].size())};
    }
};
```

オブジェクトを返す場合はクエリ構造体の `static bool is_persistent` 変数を確認して切り替えるため、適宜テンプレート引数を持たせるなどして変数を用意する。

```cpp
template <class Lazy, bool Persistent>
struct query_apply {
	std::int64_t l, r; Lazy f;
	
	using query_type = query_apply<Lazy, Persistent>;

	// is_persistent をもとに切り替えが行われるため true になるよう適切に設定する
	static constexpr bool is_persistent = Persistent;
	
	...
	
	// is_persistent が true のときのみ、受け取ったものをコピーして返すことにする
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

## テストコードの例

データ構造、クエリの型、コンテキストの型をテンプレート引数として構築して与えれば自動でテストが行える。

```cpp
void test_array() {
	namespace st = stk::test;
	
	// standard array test
	using key_type = int;
	using tree_type = stk::randomized_tree<key_type>;
	using array_type = stk::binary_tree_array<tree_type>;
	
	using query_type = st::variant_query<
		st::query_insert<key_type, false>, 
		st::query_erase<false>,
		st::query_set<key_type, false>, 
		st::query_get
	>;
	
	using context_type = st::array_context<key_type>;
	
	st::test_random_array_operations<array_type, query_type, context_type>(0, 123);
	st::test_random_array_operations<array_type, query_type, context_type>(1000, 1234);
	
}
```

## テストコードの中身

配列とクエリを一般化しているので lazy かどうかなどを問わずテストができる。永続は `std::vector<naive_array<T>>` を持つ必要があるため別の関数になっている。

将来的にはデータ構造を一般化するのもいいかもしれない。

```cpp
template <class Array, class Query, class Context>
void test_random_array_operations(const int N, const std::uint64_t seed) {
	using T = Array::key_type;
	using State = array_state;
	
	Array A;
	naive_array<T> B;
	
	// Context は全体を通してひとつだけ使う
	Context context(seed);
	
	for(int i = 0; i < N; ++i) {
		query_insert<T, false> q{i, context.key_gen(context.rng)};
		q.execute(A, B, context);
	}
	
	static_assert(query_concept<Query, Context, State>);
	
	for(int i = 0; i < 10000; ++i) {
		State state{A.size()}; // State は毎回生成する
		Query query = Query::generate(context, state);
		query.execute(A, B, context);
	}
	
	for(const auto& [k, v] : context.cnt) {
		printf("%-8s %d\n", k.c_str(), v);
	}
	
	std::cout << "OK\n";
}
```
