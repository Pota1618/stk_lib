#pragma once

#include "stk/data_structure/dsu/persistent_dsu.hpp"

#include <iostream>

void code_thanks_festival_2017_h() {
	int N, M; std::cin >> N >> M;
	std::vector<stk::dsu<true>> ufs(1, stk::dsu<true>(N));
	
	for(int i = 0; i < M; ++i) {
		int a, b; std::cin >> a >> b;
		--a; --b;
		ufs.emplace_back(ufs.back().merge(a, b).first);
	}
	
	int Q; std::cin >> Q;
	while(Q--) {
		int x, y; std::cin >> x >> y;
		--x; --y;
		int left = 0, right = (int)ufs.size();
		while(right - left > 1) {
			int mid = (left + right) / 2;
			if(ufs[mid].same(x, y)) right = mid;
			else left = mid;
		}
		if(right == M + 1) right = -1;
		std::cout << right << std::endl;
	}
}
