/*
https://judge.yosupo.jp/problem/associative_array

無限に長い全部の要素が $0$ の配列 $a$ があります。以下で説明されるクエリを順に $Q$ 回処理してください。

-   `0 $k$ $v$`: $a[k] \gets v$
-   `1 $k$`: Print $a[k]$

## 制約

-   $1 \leq Q \leq 10^{6}$
-   $0 \leq k, v \leq 10^{18}$
*/

#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include <iostream>
using namespace std;

int main() {
    using Key = long long;
    using Value = long long;
    using Pair = std::pair<const Key, Value>;
    using Tree = stk::randomized_tree<Pair>;
    
    stk::binary_tree_map<Tree> mp;
    
    int Q; cin >> Q;
    while(Q--) {
        int q; cin >> q;
        if(q == 0) {
            Key k;
            Value v;
            cin >> k >> v;
            mp[k] = v;
        }
        else {
            Key k; cin >> k;
            std::cout << mp[k] << '\n';
        }
    }
}
