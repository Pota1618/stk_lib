#pragma once

#include <cassert>
#include <stdexcept>
#include <utility>

#include "tests/support/persistent_query.hpp"

namespace stk::test::map {

template <class Key, class Value, bool Persistent = false>
struct query_insert {
    Key key;
	Value val;
    
    using query_type = query_insert<Key, Value, Persistent>;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // insert existing elements
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
			auto p = state.actual.get(idx);
            return query_type {
				.key = p.first,
				.val = p.second
			};
        }
        else {
            // insert random value
            return query_type{
				.key = context.key_gen(context.rng),
				.val = context.value_gen(context.rng)
			};
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto [it_a, inserted_a] = actual.insert(std::make_pair(key, val));
        auto [it_b, inserted_b] = expected.insert(std::make_pair(key, val));
        assert((*it_a).second == (*it_b).second);
        assert(inserted_a == inserted_b);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto [new_a, res_a] = actual.insert(std::make_pair(key, val));
        auto new_b = expected;
        auto res_b = new_b.insert(std::make_pair(key, val));
        assert(res_a == res_b.second);
        return std::make_pair(new_a, new_b);
    }
};

template <class T, bool Persistent = false>
struct query_erase {
    T key;
    
    using query_type = query_erase;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // erase existing elements
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx).first };
        }
        else {
            // erase random value
            return query_type{ .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto cnt_a = actual.erase(key);
        auto cnt_b = expected.erase(key);
        assert(cnt_a == cnt_b);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto [new_a, cnt_a] = actual.erase(key);
        auto new_b = expected;
        auto cnt_b = new_b.erase(key);
        assert(cnt_a == cnt_b);
        return std::make_pair(new_a, new_b);
    }
};

template <class Key, class Value, bool Persistent = false>
struct query_set {
    Key key;
	Value val;
    
    using query_type = query_set<Key, Value, Persistent>;
    static constexpr bool is_persistent = Persistent;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // insert at existing key
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
			auto p = state.actual.get(idx);
            return query_type {
				.key = p.first,
				.val = context.value_gen(context.rng)
			};
        }
        else {
            // insert random value
            return query_type{
				.key = context.key_gen(context.rng),
				.val = context.value_gen(context.rng)
			};
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        // expected[key] = actual[key] = val;
        expected[key] = val;
        actual.set(key, val);
    }
    
    template <class Actual, class Expected, class Context>
	std::pair<Actual, Expected> execute(Actual& actual, Expected& expected, Context&) const 
	requires is_persistent {
        auto new_a = actual.set(key, val);
        auto new_b = expected;
        new_b[key] = val;
        return std::make_pair(new_a, new_b);
    }
};

template <class T>
struct query_at {
    T key;
    
    using query_type = query_at;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // 存在する要素のキーを取得
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx).first };
        }
        else {
            // ランダムなキーを生成（std::out_of_range のテスト用）
            return query_type { .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        bool threw_a = false;
        bool threw_b = false;
        
        // std::map::at の戻り値から参照や const を外して値を保持する型を取得
        using ValueType = std::remove_cvref_t<decltype(expected.at(key))>;
        ValueType val_a{};
        ValueType val_b{};

        try {
            val_a = actual.at(key);
        } catch (const std::out_of_range&) {
            threw_a = true;
        }

        try {
            val_b = expected.at(key);
        } catch (const std::out_of_range&) {
            threw_b = true;
        }

        // 例外の有無が一致しているか検証
        assert(threw_a == threw_b);
        
        // どちらも正常に取得できた場合は値が一致するか検証
        if (!threw_a) {
            assert(val_a == val_b);
        }
    }
};

template <class T>
struct query_count {
    T key;
    
    using query_type = query_count<T>;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State& state) {
        if(context.rng.boolean() && state.actual.size()) {
            // 存在する要素のキーを取得
            std::int64_t idx = context.rng.integer((std::int64_t)0, state.actual.size());
            return query_type { .key = state.actual.get(idx).first };
        }
        else {
            // ランダムなキーを生成（std::out_of_range のテスト用）
            return query_type { .key = context.key_gen(context.rng) };
        }
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        int64_t cnt_a = actual.count(key);
        int64_t cnt_b = (int64_t)expected.count(key);
        assert(cnt_a == cnt_b);
    }
};

template <class T>
struct query_prod {
    T lx, rx;
    
    using query_type = query_prod<T>;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State&) {
        auto l = context.key_gen(context.rng);
        auto r = context.key_gen(context.rng);
        if(l > r) std::swap(l, r);
        return query_type {l, r};
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto prod_a = actual.prod(lx, rx);
        auto prod_b = Context::monoid_type::e();
        {
            auto it_r = expected.lower_bound(rx);
            for(auto it = expected.lower_bound(lx); it != it_r; ++it) {
                prod_b = Context::monoid_type::op((*it).second, prod_b);
            }
        }
        assert(prod_a == prod_b);
    }
};

template <class Key, class Lazy>
struct query_apply {
    Key lx, rx;
    Lazy f;
    
    using query_type = query_apply<Key, Lazy>;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State&) {
        auto l = context.key_gen(context.rng);
        auto r = context.key_gen(context.rng);
        if(l > r) std::swap(l, r);
        auto x = context.lazy_gen(context.rng);
        return query_type {l, r, x};
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        actual.apply(lx, rx, f);
        {
            auto it_r = expected.lower_bound(rx);
            for(auto it = expected.lower_bound(lx); it != it_r; ++it) {
                (*it).second = Context::map_monoid_type::mapping(f, (*it).second);
            }
        }
    }
};

template <class K, class V>
using persistent_insert = persistent_query<query_insert<K, V, true>>;

template <class K>
using persistent_erase = persistent_query<query_erase<K, true>>;

template <class K, class V>
using persistent_set = persistent_query<query_set<K, V, true>>;

template <class K>
using persistent_at = persistent_query<query_at<K>>;

template <class K>
using persistent_count = persistent_query<query_count<K>>;

template <class K>
using persistent_prod = persistent_query<query_prod<K>>;

} // stk::test::map
