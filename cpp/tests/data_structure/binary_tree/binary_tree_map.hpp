#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/data_structure/binary_tree/persistent_binary_tree_map.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include <iostream>

namespace stk::test {

void test_binary_tree_map() {
    using Key = std::string;
    using Value = int;
    using Pair = std::pair<const Key, Value>;
    using Tree = stk::randomized_tree<Pair>;
    
    stk::basic_binary_tree_map<Tree> mp;
    
    mp.insert({"seven", 7});
    mp.insert({"three", 3});
    mp.at("seven") = 777;
    
    try { mp.at("five"); }
    catch (const std::exception& e) { std::cout << e.what() << std::endl; }
    
    mp["five"] = 55;
    
    for(Pair& p : mp) {
        printf("%-10s %d\n", p.first.c_str(), p.second);
        // p.first = "aaa"; // error
        p.second = 99999;
    }
    for(auto& [k, v] : mp) {
        printf("%-10s %d\n", k.c_str(), v);
        // k = "aaa"; // error
        v = -1;
    }
    for(auto& [k, v] : mp) {
        printf("%-10s %d\n", k.c_str(), v);
    }
}

void test_persistent_binary_tree_map() {
    using Key = std::string;
    using Value = int;
    using Tree = stk::persistent_randomized_tree<std::pair<Key, Value>>;
    using Map = stk::persistent_binary_tree_map<Tree>;
    
    std::vector<Map> mp(1);
    
    
}

} // namespace stk::test
