#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/math/algebraic_structures.hpp"
#include "stk/math/modint.hpp"

#include <iostream>

/*
|Tree|Time|Memory|
|-|-|-|
|RBST|`1028 ms`|`483.24 Mib`|
|AVL|`1488 ms`|`483.54 Mib`|
*/
int main() {
    using mint = stk::modint998244353;
    using pvector = stk::lazy_tree_vector<stk::range_affine_range_sum<mint>, true>;
    
    int N, Q; std::cin >> N >> Q;
    std::vector<mint> vec;
    vec.reserve(N);
    for(int i = 0; i < N; ++i) {
        int a; std::cin >> a;
        vec.emplace_back(mint::raw(a));
    }
    std::vector<pvector> A(Q + 1);
    A[0] = pvector(vec);
    
    for(int qi = 1; qi <= Q; ++qi) {
        int q; std::cin >> q;
        if(q == 0) {
            int k, l, r, b, c;
            std::cin >> k >> l >> r >> b >> c;
            k += 1;
            A[qi] = A[k].apply(l, r, {mint::raw(b), mint::raw(c)});
        }
        else if(q == 1) {
            int k, s, l, r;
            std::cin >> k >> s >> l >> r;
            k += 1;
            s += 1;
            A[qi] = A[k].replace(l, r, A[s].slice(l, r));
        }
        else if(q == 2) {
            int k, l, r;
            std::cin >> k >> l >> r;
            k += 1;
            std::cout << A[k].prod(l, r).val() << '\n';
        }
    }
}
