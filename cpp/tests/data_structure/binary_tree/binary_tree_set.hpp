#pragma once

#include "stk/data_structure/binary_tree/binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/persistent_binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include "tests/support/set/naive.hpp"
#include "tests/support/set/context.hpp"

#include <iostream>

namespace stk::test::set {

void test_binary_tree_set() {
    using namespace std;
    
    using T = int;
    using Set = stk::basic_binary_tree_set<stk::randomized_tree<T>, true>;
    using Iterator = stk::const_binary_tree_iterator<Set>;
    
    Set st;
    
    while(true) {
        string command; cin >> command;
        if(command == "exit") break;
        
        if(command == "insert") {
            T x; cin >> x;
            st.insert(x);
        }
        else if(command == "insertall") {
            int n; cin >> n;
            while(n--) {
                T x; cin >> x;
                st.insert(x);
            }
        }
        else if(command == "erase") {
            string type; cin >> type;
            if(type == "key") {
                T x; cin >> x;
                st.erase(x);
            }
            else if(type == "it") {
                T x; cin >> x;
                auto it = st.lower_bound(x);
                st.erase(it);
            }
            else if(type == "keyrange") {
                T lx, rx; cin >> lx >> rx;
                st.erase(lx, rx);
            }
            else if(type == "idx") {
                std::int64_t idx; cin >> idx;
                st.erase_index(idx);
            }
            else if(type == "idxrange") {
                std::int64_t l, r; cin >> l >> r;
                st.erase_index(l, r);
            }
            else {
                cout << "Invalid erase type\n";
            }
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
        else if(command == "countrange") {
            T lx, rx; cin >> lx >> rx;
            cout << st.count(lx, rx) << endl;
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
    using Set = stk::basic_binary_tree_set<stk::persistent_randomized_tree<T>>;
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

} // namespace stk::test::set
