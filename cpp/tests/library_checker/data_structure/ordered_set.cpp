/*
https://judge.yosupo.jp/problem/ordered_set

## 問題文

非負整数からなる集合 $S = \lbrace a_0,\ldots,a_{N-1}\rbrace$ が与えられます． 以下のクエリを $Q$ 回処理してください．

-   0 $x$ : $x\notin S$ ならば $x$ を $S$ に挿入する．$x\in S$ ならば何もしない．
-   1 $x$ : $x\in S$ ならば $x$ を $S$ から取り除く．$x\notin S$ ならば何もしない．
-   2 $x$ : $S$ の要素のうち昇順 $x$ 番目のものを出力する．$|S|<x$ ならば $-1$ を出力する．
-   3 $x$ : $S$ の $x$ 以下の要素の個数を出力する．
-   4 $x$ : $S$ の $x$ 以下の要素のうち最大のもの（存在しないならば $-1$）を出力する．
-   5 $x$ : $S$ の $x$ 以上の要素のうち最小のもの（存在しないならば $-1$）を出力する．

## 制約

-   $0 \leq N \leq 5 \times 10^{5}$
-   $1 \leq Q \leq 5 \times 10^{5}$
-   $0 \leq a _ 0 < \cdots < a _ {N-1} \leq 10^{9}$
-   $0\leq x \leq 10^{9}$
-   $t=2$ ならば $1\leq x$
*/

#include "stk/data_structure/binary_tree/binary_tree_set.hpp"
#include "stk/data_structure/binary_tree/tree/randomized_tree.hpp"

#include <iostream>
using namespace std;

int main() {
    using Tree = stk::randomized_tree<int>;
    using Set = stk::basic_binary_tree_set<Tree>;
    
    int N, Q; cin >> N >> Q;
    
    Set st;
    for(int i = 0; i < N; ++i) {
        int a; cin >> a;
        st.insert(a);
    }
    
    while(Q--) {
        int q; cin >> q;
        if(q == 0) {
            int x; cin >> x;
            st.insert(x);
        }
        else if(q == 1) {
            int x; cin >> x;
            st.erase(x);
        }
        else if(q == 2) {
            int k; cin >> k;
            --k;
            if(k >= st.size()) cout << -1 << '\n';
            else cout << st.get(k) << '\n';
        }
        else if(q == 3) {
            int x; cin >> x;
            auto it = st.upper_bound(x);
            cout << it.get_idx() << '\n';
        }
        else if(q == 4) {
            int x; cin >> x;
            auto it = st.upper_bound(x);
            if(it == st.begin()) cout << -1 << '\n';
            else {
                --it;
                cout << *it << '\n';
            }
        }
        else if(q == 5) {
            int x; cin >> x;
            auto it = st.lower_bound(x);
            if(it == st.end()) cout << -1 << '\n';
            else cout << *it << '\n';
        }
    }
}
