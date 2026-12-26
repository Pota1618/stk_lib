#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include <iostream>

/* ランダムテスト未完了 */

int main() {
	// key は適当な map monoid でよい。
    using map_type = stk::lazy_ordered_map<
        stk::range_affine_range_sum<int>,
        stk::range_affine_range_sum<int>>;
        
	const auto print_map = [](const map_type& mp) {
		for(auto [k, v] : mp) {
			std::cout << k << " " << v << std::endl;
		}
		std::cout << std::endl;
	};
		
    map_type mp;
	for(int i = 0; i < 24; i += 3) {
		mp.set(i - 10, i / 3);
	}
	print_map(mp);
	
	// [-5, 8) を x10
	// 一つのノードが一つの要素を表現するため
	// B 分木のように存在しない要素を区間としては作れない
	mp.apply(-5, 8, {10, 0});
	std::cout << mp.at(-4) << std::endl;
	
	print_map(mp);
}
