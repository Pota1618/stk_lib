#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/math/algebraic_structures.hpp"

#include <iostream>

void example_vector() {
    std::cout << "stk::vector example\n";
    
    stk::tree_vector<int> vec;
    
	vec.insert(0, 3); // {3}
	vec.insert(1, 8); // {3, 8}
	vec.insert(1, 5); // {3, 5, 8}
	vec.insert(2, 7); // {3, 5, 7, 8}
	vec.insert(0, 1); // {1, 3, 5, 7, 8}
	vec.set(4, 9); // {1, 3, 5, 7, 9}
	std::cout << vec.get(2) << std::endl; // 5
	
    vec.erase(2); // {1, 3, 7, 9}
    for(int v : vec) std::cout << v << " ";
    std::cout << std::endl;
    
    vec.erase(1, 3); // {1, 9}
	for(int v : vec) std::cout << v << " ";
    std::cout << std::endl;
    
    vec[1] = 10;
    for(int v : vec) std::cout << v << " ";
    std::cout << std::endl;
}

void example_foldable_vector() {
    std::cout << "stk::foldable_vector example\n";
    
    // stk/math/algebraic_structures.hpp
    using monoid_type = stk::add_monoid<int>;
    stk::foldable_tree_vector<monoid_type> vec = {0,1,2,3,4,5,6,7};
    
    std::cout << "3 + 4 + 5 + 6 = ";
    std::cout << vec.prod(3, 7) << std::endl;
    
    // 内部の更新処理があり参照を返せないため set を使う
    vec.set(5, 100);
    std::cout << "3 + 4 + 100 + 6 = ";
    std::cout << vec.prod(3, 7) << std::endl;
}

void example_lazy_vector() {
    std::cout << "stk::lazy_vector example\n";
    
    using map_monoid_type = stk::range_affine_range_sum<int>;
    stk::lazy_tree_vector<map_monoid_type> vec = {0,1,2,3,4,5,6,7};
    
    // [3, 6) を x100
    vec.apply(3, 6, {100, 0});
    for(int a : vec) std::cout << a << " ";
    std::cout << std::endl;
    
    // [5, 7) を削除
    vec.erase(5, 7);
    for(int a : vec) std::cout << a << " ";
    std::cout << std::endl;
}

void example_reversible_lazy_vector() {
    std::cout << "stk::reversible_lazy_vector example\n";
    
    using map_monoid_type = stk::range_affine_range_sum<int>;
    stk::reversible_lazy_tree_vector<map_monoid_type> vec = {0,1,2,3,4,5,6,7};
    vec.apply(3, 6, {100, 0});
    
    // [1, 5) を反転
    vec.reverse(1, 5);
    for(int a : vec) std::cout << a << " ";
    std::cout << std::endl;
    std::cout << "300 + 2 + 1 + 500 = " << vec.prod(2, 6) << std::endl;
}

int main() {
    example_vector();
    example_foldable_vector();
    example_lazy_vector();
    example_reversible_lazy_vector();
}
