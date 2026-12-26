#include "stk/data_structure/binary_tree/binary_tree_map.hpp"
#include "stk/math/modint.hpp"
#include <iostream>

int main() {
    using mint = stk::modint998244353;
    using map_type = stk::foldable_ordered_map<
        stk::add_monoid<int>,
        stk::affine_monoid<mint>>;
        
    map_type mp;
    int N, Q; std::cin >> N >> Q;
    while(Q--) {
        int q; std::cin >> q;
        if(q == 0) {
            int p, c, d;
            std::cin >> p >> c >> d;
            mp.set(p, {c, d});
        }
        else {
            int l, r, x; std::cin >> l >> r >> x;
            auto f = mp.prod(l, r);
            std::cout << (f.first * x + f.second).val() << '\n';
        }
    }
}
