#pragma once

#include "stk/data_structure/binary_tree/binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/persistent_binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/support/random.hpp"
#include "tests/support/value_generator.hpp"

#include <iostream>
#include <set>

namespace stk::test {
    
struct set_state {};

template <class Key>
struct set_context {
    random_generator rng;
    value_generator<Key> key_gen;
    explicit set_context(std::uint64_t seed) : rng(seed) {}
};

template <class T>
struct naive_set {
    std::set<T> data_;
    using iterator_type = std::set<T>::iterator;
    auto insert(const T& x) {
        return data_.insert(x);
    }
    auto erase(const T& x) {
        return data_.erase(x);
    }
};

template <class T>
struct query_insert {
    T key;
    
    using query_type = query_insert;
    
    template <class State>
    static bool available(const State&) { return true; }
    
    template <class Context, class State>
    static query_type generate(Context& context, const State&) {
        return query_type{ context.key_gen(context.rng) };
    }
    
    template <class Actual, class Expected, class Context>
    void execute(Actual& actual, Expected& expected, Context&) const {
        auto [it_a, inserted_a] = actual.insert(key);
        auto [it_b, inserted_b] = expected.insert(key);
        assert(*it_a == *it_b);
        assert(inserted_a == inserted_b);
    }
};
    
template <class Set, class Query, class Context>
void test_random_set_operations(const std::uint64_t seed) {
    using T = Set::key_type;
    using State = set_state;
    
    Set A;
    naive_set<T> B;
    
    Context context(seed);
    
    // static_assert(query_concept<Query, Context, State>);
    
    for(int i = 0; i < 4; ++i) {
        State state{};
        Query query = Query::generate(context, state);
        query.execute(A, B, context);
    }
}

void test_binary_tree_set() {
    using namespace std;
    
    using T = int;
    using Set = stk::binary_tree_set<stk::randomized_tree<T>>;
    using Iterator = stk::const_binary_tree_iterator<Set>;
    
    Set st;
    
    while(true) {
        string command; cin >> command;
        if(command == "exit") break;
        
        if(command == "insert") {
            T x; cin >> x;
            st.insert(x);
        }
        else if(command == "erase") {
            T x; cin >> x;
            st.erase(x);
        }
        else if(command == "lb") {
            T x; cin >> x;
            Iterator it = st.lower_bound(x);
            if(it == st.end()) cout << "st.end()" << endl;
            else cout << "idx " << it.get_idx() << ", " << *it << std::endl;
        }
        else if(command == "ub") {
            T x; cin >> x;
            Iterator it = st.upper_bound(x);
            if(it == st.end()) cout << "st.end()" << endl;
            else cout << "idx " << it.get_idx() << ", " << *it << std::endl;
        }
        else if(command == "count") {
            T x; cin >> x;
            cout << st.count(x) << endl;
        }
        else {
            cout << "Invalid Command" << endl;
        }
        
        for(T x : st) cout << x << " ";
        cout << endl;
    }
}

void test_persistent_binary_tree_set() {
    using namespace std;
    
    using T = int;
    using Set = stk::persistent_binary_tree_set<stk::persistent_randomized_tree<T>>;
    using Iterator = stk::const_binary_tree_iterator<Set>;
    
    vector<Set> st(1);
    
    while(true) {
        cout << "history size = " << st.size() << endl;
        
        string command; cin >> command;
        if(command == "exit") break;
        
        auto InputTime = [&](int& t) -> bool {
            cin >> t;
            return t < (int)st.size();
        };
        auto Print = [&](int t) {
            printf("[%03d] : ", t);
            for(auto x : st[t]) cout << x << " ";
            cout << endl;
        };
        
        if(command == "insert") {
            int time;
            if(!InputTime(time)) continue;
            
            T x; cin >> x;
            st.emplace_back(st[time].insert(x));
        }
        else if(command == "erase") {
            int time;
            if(!InputTime(time)) continue;
            
            T x; cin >> x;
            st.emplace_back(st[time].erase(x));
        }
        else if(command == "lb") {
            int time;
            if(!InputTime(time)) continue;
            
            T x; cin >> x;
            Iterator it = st[time].lower_bound(x);
            if(it == st[time].end()) cout << "end()\n";
            else cout << "idx " << it.get_idx() << ", " << *it << std::endl;
        }
        else if(command == "print") {
            int time;
            if(!InputTime(time)) continue;
            
            Print(time);
        }
        else {
            cout << "Invalid Command" << endl;
        }
    }
}

} // namespace stk::test
