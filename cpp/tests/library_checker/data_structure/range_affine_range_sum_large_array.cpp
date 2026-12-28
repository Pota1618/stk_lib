#include "stk/data_structure/segment_tree/sparse_lazy_segment_tree.hpp"
#include "stk/math/algebraic_structures.hpp"
#include "stk/math/modint.hpp"

#include <iostream>

int main() {
    using namespace std;
    int N, Q; cin >> N >> Q;
    using mint = stk::modint998244353;
    
    using MM = stk::range_affine_range_sum<mint>;
    using Seg = stk::sparse_lazy_segment_tree<MM, false>;
    
    Seg seg;
    
    while(Q--) {
        int q; cin >> q;
        if(q == 0) {
            int l, r, b, c; cin >> l >> r >> b >> c;
            seg.apply(l, r, {b, c});
        }
        else {
            int l, r; cin >> l >> r;
            auto res = seg.prod(l, r);
            cout << res.val() << '\n';
        }
    }
}
