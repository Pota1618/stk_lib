#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
#include "stk/math/modint.hpp"
#include "stk/math/algebraic_structures.hpp"

using mint = stk::modint998244353;
using namespace std;
using ll = long long;

int main() {
	stk::reversible_lazy_tree_vector<stk::range_affine_range_sum<mint>> st;
	int N, Q; cin >> N >> Q;
	for(int i = 0; i < N; ++i) {
		ll a; cin >> a;
		st.insert(i, a);
	}
	
	for(int qi = 0; qi < Q; ++qi) {
		ll q; cin >> q;
		if(q == 0) {
			ll i, x; cin >> i >> x;
			st.insert(i, x);
		}
		else if(q == 1) {
			ll i; cin >> i;
			st.erase(i);
		}
		else if(q == 2) {
			ll l, r; cin >> l >> r;
			st.reverse(l, r);
		}
		else if(q == 3) {
			ll l, r, b, c; cin >> l >> r >> b >> c;
			st.apply(l, r, {b, c});
		}
		else if(q == 4) {
			ll l, r; cin >> l >> r;
			mint ans = st.prod(l, r);
			cout << ans.val() << '\n';
		}
	}
}
