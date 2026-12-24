#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/math/algebraic_structures.hpp"

#include <iostream>

void example_persistent_vector() {
    std::cout << "stk persistent vector example\n";
    
	// 第二引数を true で永続性 (persistency) を有効化
	using pvector = stk::tree_vector<int, true>;
	
	const auto print_vector = [](const pvector& vec, int id) -> void {
        std::cout << id << ": ";
		for(const auto& x : vec) std::cout << x << " ";
		std::cout << std::endl;
	};
	
    // 最初のデータを構築
	const pvector vec0 = {0,1,2,3,4,5,6};
	
	// 変更が加わると新しいデータ構造オブジェクトを返す
    // 元のデータは変更しないので const でも変更クエリが呼べる
	const pvector vec1 = vec0.erase(2, 4); // {0,1,4,5,6}
	
	print_vector(vec0, 0);
	print_vector(vec1, 1);
    
    // {0,1,4}, {5,6} に分割
    const auto [vec2, vec3] = vec1.split(3);
    print_vector(vec2, 2);
    print_vector(vec3, 3);
    
    // 元のデータは変更されていない
    print_vector(vec0, 0);
    print_vector(vec1, 1);
    
    // コピーは O(1)
    const pvector vec4 = vec2;
    const pvector vec5 = vec4.insert(1, 10);
    print_vector(vec4, 4);
    print_vector(vec5, 5);
}

void example_persistent_vector_queries() {
    std::cout << "stk persistent vector query examples\n";
    
    // 融合永続的反転可能遅延伝播平衡二分探索木配列
    // Confluently persistent reversible lazy balanced binary search tree-based array
    using map_monoid_type = stk::range_affine_range_sum<int>;
    using pvector = stk::reversible_lazy_tree_vector<map_monoid_type, true>;
    
    const auto print_vector = [](const pvector& vec, int id) -> void {
        std::cout << id << ": ";
		for(const auto& x : vec) std::cout << x << " ";
		std::cout << std::endl;
	};
    
    std::vector<pvector> vecs(1, {1,2,3,4,5,6});
    print_vector(vecs[0], 0);
    
    std::cout << "vecs[1] = Add 10 to { t=0, [1, 5) }\n";
    vecs.emplace_back(vecs[0].apply(1, 5, {1, 10}));
    print_vector(vecs[1], 1);
    
    std::cout << "vecs[2] = reverse { t=1, [2, 6) }\n";
    vecs.emplace_back(vecs[1].reverse(2, 6));
    print_vector(vecs[2], 2);
    
    std::cout << "vecs[3] = reverse { t=1, [0, 3) }\n";
    vecs.emplace_back(vecs[1].reverse(0, 3));
    print_vector(vecs[3], 3);
    
    std::cout << "vecs[4] = (slice { t=2, [0, 3) }) + (slice { t=3, [3, 6) })\n";
    const auto a0 = vecs[2].slice(0, 3);
    const auto a1 = vecs[3].slice(3, 6);
    vecs.emplace_back(a0.merge(a1));
    print_vector(vecs[4], 4);
    
    std::cout << "vecs[5] = reverse vecs[4]\n";
    vecs.emplace_back(vecs[4].reverse(0, vecs[4].size()));
    print_vector(vecs[5], 5);
    
    std::cout << "prod { t=5, [1, 4) } = " << vecs[5].prod(1, 4) << std::endl;
    
    std::cout << "print all\n";
    for(std::uint64_t i = 0; i < vecs.size(); ++i) {
        print_vector(vecs[i], i);
    }
}

int main() {
	example_persistent_vector();
    example_persistent_vector_queries();
}
