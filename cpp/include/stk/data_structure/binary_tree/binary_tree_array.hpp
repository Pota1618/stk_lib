#pragma once

#include <cassert>

#include "internal/binary_tree_concepts.hpp"
#include "internal/binary_tree_iterator.hpp"
#include "internal/storage.hpp"

namespace stk {

template <binary_tree_concept Tree>
class basic_binary_tree_array {
// unique allocator でなければパスコピーが行われる
    inline static constexpr bool is_persistent = !std::same_as<
		typename Tree::allocator_type,
		internal::unique_allocator<typename Tree::node_type>>;
    inline static constexpr bool is_foldable = foldable_binary_tree_concept<Tree>;
    inline static constexpr bool is_lazy = lazy_binary_tree_concept<Tree>;
    inline static constexpr bool is_reversible = reversible_binary_tree_concept<Tree>;
public:
    using tree_type = Tree;
    using node_type = tree_type::node_type;
    using node_ptr_type = tree_type::node_ptr_type;
    using key_type = node_type::key_type;
    using iterator_type = std::conditional_t<is_persistent,
		const_binary_tree_iterator<basic_binary_tree_array>,
		binary_tree_iterator<basic_binary_tree_array>>;
    
protected:
    friend class internal::binary_tree_root_access;
    node_ptr_type root;
    inline static constexpr auto& pool = tree_type::pool;
    inline static constexpr node_ptr_type nil = 0;
    
public:
    basic_binary_tree_array() : root(nil) {}
    
    basic_binary_tree_array(const basic_binary_tree_array& other) requires (is_persistent) 
        : root(pool.retain(other.root)) {}
        
    basic_binary_tree_array(basic_binary_tree_array&& other) noexcept
        : root(std::exchange(other.root, nil)) {}
        
public:
    explicit basic_binary_tree_array(const std::vector<key_type>& vec) : root(nil) {
        root = build(vec, 0, static_cast<int64_t>(vec.size()));
    }
    
    basic_binary_tree_array(std::initializer_list<key_type> init) : root(nil) {
        root = build(init.begin(), 0, static_cast<int64_t>(init.size()));
    }
    
private:
    explicit basic_binary_tree_array(node_ptr_type root) : root(root) {}
    
public:
    ~basic_binary_tree_array() { pool.free(root); }
    
    void swap(basic_binary_tree_array& other) noexcept {
        std::swap(root, other.root);
    }
    
public:
    basic_binary_tree_array& operator=(basic_binary_tree_array other) {
        swap(other);
        return *this;
    }
    
    int64_t size() const { return pool[root].size(); }
    iterator_type begin() const { return iterator_type(0, this); }
    iterator_type end() const { return iterator_type(size(), this); }
    
    const key_type& get(int64_t idx) const requires (!is_persistent && !is_foldable) {
        assert(0 <= idx && idx < size());
        return pool[tree_type::get(pool.retain(root), idx)].key;
    }
    
    key_type& get(int64_t idx) requires (!is_persistent && !is_foldable) {
        assert(0 <= idx && idx < size());
        return pool[tree_type::get(pool.retain(root), idx)].key;
    }
    
    key_type get(int64_t idx) const requires (is_persistent || is_foldable) {
        assert(0 <= idx && idx < size());
        if constexpr (is_lazy && is_reversible)
            return get_reversible_lazy_impl(root, idx);
        else if constexpr (is_lazy)
            return get_lazy_impl(root, idx);
        else
            return get_impl(root, idx);
    }
    
    const key_type& operator[](int64_t idx) const requires (!is_persistent && !is_foldable) {
        return get(idx);
    }
    
    key_type& operator[](int64_t idx) requires (!is_persistent && !is_foldable) {
        return get(idx);
    }
    
    key_type operator[](int64_t idx) const requires (is_persistent || is_foldable) {
        return get(idx);
    }
    
    // idx 番目に要素を挿入
    basic_binary_tree_array insert(std::int64_t idx, const key_type& x) const
    requires (is_persistent) {
        assert(0 <= idx && idx <= size());
        return basic_binary_tree_array(tree_type::insert(pool.retain(root), idx, pool.allocate(node_type(x))));
    }
    
    // idx 番目に要素を挿入
    iterator_type insert(std::int64_t idx, const key_type& x) requires
    (!is_persistent) {
        assert(0 <= idx && idx <= size());
        root = tree_type::insert(root, idx, pool.allocate(node_type(x)));
        return iterator_type(idx, this);
    }
    
    // idx 番目の要素を削除
    basic_binary_tree_array erase(int64_t idx) const
    requires (is_persistent) {
        assert(0 <= idx && idx < size());
        return basic_binary_tree_array(tree_type::erase(pool.retain(root), idx));
    }
    
    // idx 番目の要素を削除
    void erase(int64_t idx)
    requires (!is_persistent) {
        assert(0 <= idx && idx < size());
        root = tree_type::erase(root, idx);
    }
    
    // [l, r) 番目の要素を削除
    basic_binary_tree_array erase(int64_t l, int64_t r) const
    requires (is_persistent) {
        return basic_binary_tree_array(erase_impl(l, r));
    }
    
    // [l, r) 番目の要素を削除
    void erase(int64_t l, int64_t r)
    requires (!is_persistent) {
        root = erase_impl(l, r);
    }
    
    // idx 番目の要素を x で上書き
    basic_binary_tree_array set(int64_t idx, const key_type& x) const
    requires (is_persistent) {
        return basic_binary_tree_array(set_impl(idx, x));
    }
    
    // idx 番目の要素を x で上書き
    void set(std::int64_t idx, const key_type& x)
    requires (!is_persistent) {
        root = set_impl(idx, x);
    }
    
    // [l, r) 番目の積
    key_type prod(std::int64_t l, std::int64_t r) const 
    requires (is_foldable && is_persistent) {
        // internal::allocator_rollback rollback(pool);
        return prod_impl(l, r).second;
    }
    
    // [l, r) 番目の積
    key_type prod(std::int64_t l, std::int64_t r) 
    requires (is_foldable && !is_persistent) {
        auto [new_root, res] = prod_impl(l, r);
        root = new_root;
        return res;
    }
    
    // [l, r) 番目に f を適用
    template <class Node = node_type>
    requires (is_lazy && is_persistent)
    basic_binary_tree_array apply(std::int64_t l, std::int64_t r, const Node::lazy_type& f) const {
        auto new_root = apply_impl(l, r, f);
        return basic_binary_tree_array(new_root);
    }
    
    // [l, r) 番目に f を適用
    template <class Node = node_type>
    requires (is_lazy && !is_persistent)
    void apply(int64_t l, int64_t r, const Node::lazy_type& f) {
        root = apply_impl(l, r, f);
	}
    
    // [l, r) を反転
    basic_binary_tree_array reverse(std::int64_t l, std::int64_t r) const 
    requires (is_reversible && is_persistent) {
        return basic_binary_tree_array(reverse_impl(l, r));
    }
    
    // [l, r) を反転
    void reverse(std::int64_t l, std::int64_t r)
    requires (is_reversible && !is_persistent) {
		root = reverse_impl(l, r);
    }
    
    // [0, k), [k, size()) に分割
    std::pair<basic_binary_tree_array, basic_binary_tree_array> split(std::int64_t k) const 
    requires (is_persistent) {
        assert(0 <= k && k <= size());
        auto [tl, tr] = tree_type::split(pool.retain(root), k);
        return std::make_pair(basic_binary_tree_array(tl), basic_binary_tree_array(tr));
    }
    
    // 右側に配列を接続
    basic_binary_tree_array merge(basic_binary_tree_array arr) const
    requires (is_persistent) {
        auto new_root = tree_type::merge(pool.retain(root), std::exchange(arr.root, 0));
        return basic_binary_tree_array(new_root);
    }
    
    // [l, r) を複製
    basic_binary_tree_array slice(std::int64_t l, std::int64_t r) const
    requires (is_persistent) {
        auto new_root = slice_impl(pool.retain(root), l, r);
        return basic_binary_tree_array(new_root);
    }
    
    // [l, r) を削除して arr を挿入
    basic_binary_tree_array replace(std::int64_t l, std::int64_t r, basic_binary_tree_array arr) const
    requires (is_persistent) {
        assert(l <= r);
        auto new_root = replace_impl(pool.retain(root), l, r, std::exchange(arr.root, nil));
        return basic_binary_tree_array(new_root);
    }
    
    // l に配列 arr を挿入
    basic_binary_tree_array insert(std::int64_t l, basic_binary_tree_array arr)
    requires (is_persistent) {
        assert(0 <= l && l <= size());
        auto [orig_l, orig_r] = tree_type::split(pool.retain(root), l);
        auto new_root = tree_type::merge(tree_type::merge(orig_l, pool.retain(arr.root)), orig_r);
        return basic_binary_tree_array(new_root);
    }
    
private:
    template <typename RandomAccessArray>
    node_ptr_type build(const RandomAccessArray& arr, int64_t l, int64_t r) {
        if (l >= r) return nil;
        int64_t mid = l + (r - l) / 2;
        node_ptr_type new_root = pool.allocate(node_type(arr[mid]));
        pool[new_root].left = build(arr, l, mid);
        pool[new_root].right = build(arr, mid + 1, r);
        tree_type::update(new_root);
        return new_root;
    }
    
    inline node_ptr_type set_impl(std::int64_t idx, const key_type& x) const {
        assert(0 <= idx && idx < size());
        auto new_root = tree_type::erase(pool.retain(root), idx);
        return tree_type::insert(new_root, idx, pool.allocate(node_type(x)));
    }
    
    static key_type get_impl(node_ptr_type t, std::int64_t k) {
        assert(0 <= k && k < pool[t].size());

        while (true) {
            auto& nd = pool[t];

            auto l = nd.left;
            auto r = nd.right;

            const auto sz = pool[l].size();

            if (sz == k) {
                return nd.key;
            }

            if (k < sz) {
                t = l;
            } else {
                k -= sz + 1;
                t = r;
            }
        }
    }
    
    static key_type get_lazy_impl(node_ptr_type t, std::int64_t k)
    requires (is_lazy) {
        using MM = typename node_type::map_monoid;
        using LM = typename node_type::lazy_monoid;

        assert(0 <= k && k < pool[t].size());

        auto f = LM::e();

        while (true) {
            auto& nd = pool[t];

            auto l = nd.left;
            auto r = nd.right;

            const auto sz = pool[l].size();

            if (sz == k) {
                return MM::mapping(f, nd.key);
            }

            // 子ノードに伝播すべき情報の累積
            if (nd.has_lazy()) {
                f = LM::op(f, nd.lazy);
            }

            if (k < sz) {
                t = l;
            } else {
                k -= sz + 1;
                t = r;
            }
        }
    }
    
    static key_type get_reversible_lazy_impl(node_ptr_type t, std::int64_t k)
    requires (is_reversible && is_lazy) {
        using MM = typename node_type::map_monoid;
        using LM = typename node_type::lazy_monoid;

        assert(0 <= k && k < pool[t].size());

        auto f = LM::e();
        bool flip = false;

        while (true) {
            auto& nd = pool[t];

            auto l = nd.left;
            auto r = nd.right;

            if (flip) std::swap(l, r);

            const auto sz = pool[l].size();

            if (sz == k) {
                return MM::mapping(f, nd.key);
            }

            // 子ノードに伝播すべき情報の累積
            if (nd.has_lazy()) {
                f = LM::op(f, nd.lazy);
                flip ^= nd.rev();
            }

            if (k < sz) {
                t = l;
            } else {
                k -= sz + 1;
                t = r;
            }
        }
    }
    
    inline node_ptr_type erase_impl(std::int64_t l, std::int64_t r) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        if(l >= r) return pool.retain(root);
        node_ptr_type tl, tm, tr;
        std::tie(tm, tr) = tree_type::split(pool.retain(root), r);
        std::tie(tl, tm) = tree_type::split(tm, l);
        pool.free(tm);
        return tree_type::merge(tl, tr);
    }
    
    inline std::pair<node_ptr_type, key_type> prod_impl(std::int64_t l, std::int64_t r) const 
    requires (is_foldable) {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        if(l >= r) {
            return std::make_pair(root, node_type::key_monoid::e());
        }

        node_ptr_type nl, nm, nr;
        std::tie(nl, nm) = tree_type::split(pool.retain(root), l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		
        if constexpr (is_persistent) {
            auto res = pool[nm].prod;
            
            pool.free(nl);
            pool.free(nm);
            pool.free(nr);
            
            return std::make_pair(nil, std::move(res));
        }
        else {
            const auto prod = pool[nm].prod;
            auto new_root = tree_type::merge(tree_type::merge(nl, nm), nr);
            return std::make_pair(new_root, prod);
        }
    }
    
    // クラスがテンプレートでインスタンス化されると即座にすべての関数宣言（引数や戻り値の型）がチェックされ
    // node_type::lazy_type がない場合にエラーになる。
    // 関数自体をテンプレート化することで、実際に使用されるまで評価を遅延させて、
    // さらに requires を直後に置くことで存在しないときに評価されることを防いでいる。
    template <class Node = node_type>
    requires (is_lazy)
    inline node_ptr_type apply_impl(std::int64_t l, std::int64_t r, const Node::lazy_type& f) const {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());

        if (l >= r) return pool.retain(root);

        using MM = typename Node::map_monoid;

        auto dfs = [&](auto&& dfs, node_ptr_type x, std::int64_t l, std::int64_t r) -> node_ptr_type {
            // 完全被覆
            if (l == 0 && r == pool[x].size()) {
                x = pool.writable(x);
                if constexpr (reversible_binary_tree_concept<tree_type>) {
                    pool[x].map(f, false);
                } else {
                    pool[x].map(f);
                }
                return x;
            }
            
            // 遅延伝播・子ノードの永続化
            x = tree_type::prepare(x);
            
            const auto nl = pool[x].left;
            const auto nr = pool[x].right;
            const std::int64_t k = pool[nl].size();

            // 左部分木
            if (l < k) {
                pool[x].left = dfs(dfs, nl, l, std::min(r, k));
            }

            // 自身の要素
            if (l <= k && k < r) {
                pool[x].key = MM::mapping(f, pool[x].key);
            }

            // 右部分木
            if (k + 1 < r) {
                pool[x].right = dfs(dfs, nr, std::max<std::int64_t>(0, l-k-1), r-k-1);
            }

            // 区間積などの再計算
            tree_type::update(x);
            return x;
        };

        return dfs(dfs, pool.retain(root), l, r);
    }

    node_ptr_type reverse_impl(std::int64_t l, std::int64_t r) const 
    requires (is_reversible) {
        assert(0 <= l && l <= size() && 0 <= r && r <= size());
        
        if(l >= r) return pool.retain(root);
        
		node_ptr_type nl, nm, nr;
		std::tie(nl, nm) = tree_type::split(pool.retain(root), l);
		std::tie(nm, nr) = tree_type::split(nm, r-l);
		
        // split の戻り値は所有権があるが、所有者が複数ある可能性もあるので、書き換えられることを保証する
        nm = pool.writable(nm);
		pool[nm].map(node_type::lazy_monoid::e(), true);
		
		return tree_type::merge(tree_type::merge(nl, nm), nr);
    }
    
    // 木構造を変更しない実装
    node_ptr_type slice_impl(node_ptr_type t, std::int64_t l, std::int64_t r) const
    requires (is_persistent) {
        if(l >= r) {
            pool.free(t);
            return nil;
        }
        
        if(l == 0 && r == pool[t].size()) {
            return t;
        }
        
        t = tree_type::prepare(t);
        
        // [a個][1個][b個] に分ける
        auto a = pool[t].left;
        auto b = pool[t].right;
        auto k = pool[a].size();
        
        // 同時に所有されてはこまるので、元は nil にしておく
        pool[t].left = pool[t].right = nil;
        tree_type::update(t);
        
        // a だけ残す
        if (r <= k) {
            pool.free(t);
            pool.free(b);
            return slice_impl(a, l, r);
        }
        
        // b だけ残す
        if (k < l) {
            pool.free(t);
            pool.free(a);
            return slice_impl(b, l-k-1, r-k-1);
        }
        
        // 両側を再帰的に探索
        a = slice_impl(a, l, k);
        b = slice_impl(b, 0, r-k-1);
        return tree_type::join(a, t, b);
    }

    // 木構造を変更しない実装
    node_ptr_type replace_impl(node_ptr_type t, int64_t l, int64_t r, node_ptr_type m) const
    requires (is_persistent) {
        if (l == 0 && r == pool[t].size()) {
            pool.free(t);
            return m;
        }

        t = tree_type::prepare(t);

        auto a = pool[t].left;
        auto b = pool[t].right;
        auto k = pool[a].size();

        pool[t].left = pool[t].right = nil;
        tree_type::update(t);

        if (r <= k) {
            a = replace_impl(a, l, r, m);
            return tree_type::join(a, t, b);
        }

        if (k < l) {
            b = replace_impl(b, l-k-1, r-k-1, m);
            return tree_type::join(a, t, b);
        }

        // 置換区間が根の要素を含む
        pool.free(t);

        a = slice_impl(a, 0, l);
        b = slice_impl(b, r-k-1, pool[b].size());

        return tree_type::merge(tree_type::merge(a, m), b);
    }
};

} // namespace stk

#include "internal/default_binary_tree.hpp"
#include <type_traits>

namespace stk {
    template <class T, bool Persistent = false>
    using tree_vector = basic_binary_tree_array<
        std::conditional_t<Persistent,
            internal::default_persistent_tree<T>,
            internal::default_tree<T>
        >>;
    
    template <monoid_concept M, bool Persistent = false>
    using foldable_tree_vector = basic_binary_tree_array<
        std::conditional_t<Persistent,
            internal::default_persistent_foldable_tree<M>,
            internal::default_foldable_tree<M>
        >>;

    template <map_monoid_concept MM, bool Persistent = false>
    using lazy_tree_vector = basic_binary_tree_array<
        std::conditional_t<Persistent,
            internal::default_persistent_lazy_tree<MM>,
            internal::default_lazy_tree<MM>
        >>;
    
    template <map_monoid_concept MM, bool Persistent = false>
    using reversible_lazy_tree_vector = basic_binary_tree_array<
        std::conditional_t<Persistent,
            internal::default_persistent_reversible_lazy_tree<MM>,
            internal::default_reversible_lazy_tree<MM>
        >>;
}
