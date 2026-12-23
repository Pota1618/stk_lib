#include "stk/data_structure/binary_tree/binary_tree_set.hpp"
#include "stk/math/algebraic_structures.hpp"
#include <iostream>

void example_ordered_set() {
    std::cout << "stk::ordered_set example\n";
    
    using set_type = stk::ordered_set<int>;
    
    const auto print_set = [](const set_type& st) {
        for(const auto& x : st) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    };
    
    stk::ordered_set<int> st;
    for(int x : {31, 41, 59, 26, 26, 26, 26, 53, 58, 97, 93, 23}) {
        st.insert(x);
    }
    
    // 要素は重複が削除され、昇順に並ぶ
    print_set(st);
    
    if(false == st.erase(7)) {
        std::cout << "7 does not exist\n";
    }
    
    // k 番目取得
    std::cout << "st[3] = " << st.get(3) << std::endl;
    
    // 30 <= x < 53 を削除
    st.erase(30, 53);
    print_set(st);
    
    // 30 <= x < 60 の個数
    std::cout << st.count(30, 60) << std::endl;
    
    // 60 以上で最小の値
    auto it = st.lower_bound(60);
    printf("st[%lld] = %d\n", it.get_idx(), *it);
    
    // インデックスによる削除
    st.erase_index(3, 6);
    print_set(st);
}

void example_persistent_ordered_multiset() {
    std::cout << "stk persistent ordered multiset example\n";
    
    using monoid_type = stk::add_monoid<int>;
    
    // 完全永続畳込可能順序付重複集合
    // 第二引数を true で永続性を有効化
    using set_type = stk::foldable_ordered_multiset<monoid_type, true>;
    
    const auto print_set = [](const set_type& st, int t) {
        std::cout << t << " : ";
        for(const auto& x : st) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    };
    
    const set_type set0;
    
    // 永続データ構造は変更されると新しいデータ構造オブジェクトを返す
    // 元の構造を保つため const でも呼べる
    const set_type set1 = set0.insert(8);
    const set_type set2 = set1.insert(3);
    const set_type set3 = set2.insert(5);
    const set_type set4 = set3.insert(5);
    
    // 以前の構造を保つ
    print_set(set0, 0); // {}
    print_set(set1, 1); // {8}
    print_set(set2, 2); // {3, 8}
    print_set(set3, 3); // {3, 5, 8}
    print_set(set4, 4); // {3, 5, 5, 8}
    
    // 好きな状態から新たな世界線に分岐できる
    const set_type set5 = set2.insert(100);
    print_set(set5, 5); // {3, 8, 100}
    
    // 削除でも世界は分岐する {new set, erased} のペアを返す
    const set_type set6 = set4.erase(3).first;
    print_set(set6, 6); // {5, 5, 8}
}

int main() {
    example_ordered_set();
    example_persistent_ordered_multiset();
}
