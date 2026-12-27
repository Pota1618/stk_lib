#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/math/algebraic_structures.hpp"

#include <iostream>
#include <string>

void example_ordered_map() {
	std::cout << "stk::ordered_map example\n";
	// std::map と同様 key, value の型を入れる
	stk::ordered_map<std::string, int> mp;
	
	// [] で代入すると自動であらたな要素を構築する
	mp["one"] = 1;
	mp["two"] = 2;
	mp["three"] = 3;
	
	// キーは昇順にソートされるため、two, three は入れ替わる
	for(const auto& [k, v] : mp) {
		std::cout << k << " " << v << std::endl;
	}
	
	for(std::int64_t i = 1; i <= mp.size(); ++i) {
		// k 番目取得も可能
		auto& [k, v] = mp.get(i-1);
		
		// key は安全のため const になっており書き換えられない
		// k = std::string("-1")
		
		// v は参照を受け取れば書き換え可能
		v = 100 * i;
	}
	
	for(const auto& [k, v] : mp) {
		std::cout << k << " " << v << std::endl;
	}
	
	// insert は既存の値を書き換えない
	mp.insert({"one", 11});
	std::cout << mp["one"] << std::endl;
	
	// 値の削除
	mp.erase("two");
	mp.erase("three");
	
	// erase は削除したかどうかを返している
	if(!mp.erase("hundred")) {
		std::cout << "mp[\"hundred\"] does not exists.\n";
	}
	
	for(const auto& [k, v] : mp) {
		std::cout << k << " " << v << std::endl;
	}
}

void example_foldable_ordered_map() {
	std::cout << "stk foldable ordered map example\n";
	
	stk::foldable_ordered_map<std::string, stk::add_monoid<int>> mp;
	mp.set("one", 1);
	mp.set("four", 4);
	mp.set("seven", 7);
	mp.set("ten", 10);
	
	for(const auto& [k, v] : mp) {
		std::cout << k << " " << v << std::endl;
	}
	
	std::cout << "[\"g\", \"t\") : " << mp.prod("g", "t") << std::endl;
}

void example_persistent_ordered_map() {
	std::cout << "stk persistent ordered map example\n";
	
	// 第三引数を true で永続性を有効化
	using pmap = stk::ordered_map<std::string, int, true>;
	
	const pmap mp0;
	
	// mp[] の代わりに mp.set() を使う
	// 永続データ構造は、変更が加わるとそのデータ構造オブジェクトを返す
	// 元を変更しないため const で呼べる
	const pmap mp1 = mp0.set("one", 1);
	const pmap mp2 = mp1.set("two", 2);
	pmap mp3 = mp2.set("three", 3);
	
	// 要素は昇順にソートされる
	std::cout << "--- mp3 ---\n";
	for(const auto& [k, v] : mp3) {
		// value も const になるので上書きできない
		// v = 100;
		std::cout << k << " " << v << std::endl;
	}
	
	// 世界線の分岐
	const pmap mp4 = mp2.set("four", 4);
	std::cout << "--- mp4 ---\n";
	for(const auto& [k, v] : mp4) {
		std::cout << k << " " << v << std::endl;
	}
	
	// 元の状態も保存されている
	std::cout << "--- mp1 ---\n";
	for(const auto& [k, v] : mp1) {
		std::cout << k << " " << v << std::endl;
	}
}

int main() {
	example_ordered_map();
	example_foldable_ordered_map();
	example_persistent_ordered_map();
}
