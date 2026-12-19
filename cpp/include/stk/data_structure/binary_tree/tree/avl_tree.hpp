#pragma once

#include <cstdint>
#include <iostream>

#include "stk/data_structure/binary_tree/internal/binary_tree_node_concepts.hpp"
#include "stk/data_structure/binary_tree/tree/avl_tree_nodes.hpp"

namespace stk {
    
template <typename Node>
void dump_tree(const typename Node::node_ptr_type& root,
               std::ostream& os = std::cerr) {
    using node_ptr_type = typename Node::node_ptr_type;

    if (!root) {
        os << "(empty)\n";
        return;
    }

    auto dfs = [&](auto& self, const node_ptr_type& node,
                   const std::string& prefix, bool is_right,
                   bool is_root) -> void {
        if (!node) return;

        if (node->right) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "    " : "|   ");
            self(self, node->right, next_prefix, true, false);
        }

        os << prefix;
        if (!is_root) {
            os << (is_right ? ",-- " : "`-- ");
        }
        os << node->key
           << " [sz=" << Node::size(node)
           << ", h=" << +(Node::height(node))
           << ", bf=" << +(Node::height(node->left) - Node::height(node->right)) << "]\n";

        if (node->left) {
            std::string next_prefix =
                is_root ? "" : prefix + (is_right ? "|   " : "    ");
            self(self, node->left, next_prefix, false, false);
        }
    };

    dfs(dfs, root, "", false, true);
}

template <binary_tree_node_concept Node, bool EnablePathCopying>
class basic_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = node_type::node_ptr_type;
    static constexpr bool enable_path_copying = EnablePathCopying;
public:
    static node_ptr_type join(node_ptr_type tl, node_ptr_type node, node_ptr_type tr) {
        std::int8_t bf = node_type::height(tl) - node_type::height(tr);
		if (-1 <= bf && bf <= 1) {
			node->left = tl;
			node->right = tr;
			node->update();
            return node;
		}
        else if (bf > 0) {
            if constexpr (enable_path_copying) {
			    tl->right = join(duplicate_node(tl->right), node, tr);
            }
			else {
                tl->right = join(tl->right, node, tr);
            }
            return balance(tl);
		}
        else {
            if constexpr (enable_path_copying) {
                tr->left = join(tl, node, duplicate_node(tr->left));
            }
            else {
                tr->left = join(tl, node, tr->left);
            }
            return balance(tr);
		}
    }
    
    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == nullptr) return {nullptr, nullptr};
        
        // 子を独立させる
        node_ptr_type l, r;
        if constexpr (enable_path_copying) {
            l = duplicate_node(node->left);
            r = duplicate_node(node->right);
        }
        else {
            l = node->left;
            r = node->right;
        }
        
        // ルートにひとつに独立させる
		node->left = node->right = nullptr;
        
		int lsize = node_type::size(l);
		if (index < lsize) {
			auto [tl, tr] = split(l, index);
			return std::make_pair(tl, join(tr, node, r));
		}
        else if (index > lsize) {
			auto tmp = split(r, index - lsize - 1);
			return std::make_pair(join(l, node, tmp.first), tmp.second);
		} 
        else {
            return std::make_pair(l, join(nullptr, node, r));
        }
	}
    
    static node_ptr_type merge(node_ptr_type tl, node_ptr_type tr) {
        if(tl == nullptr) return tr;
        if(tr == nullptr) return tl;
        auto [tl2, mid] = split_last(tl);
        return join(tl2, mid, tr);
    }
    
    static node_ptr_type insert(node_ptr_type t, std::int64_t k, node_ptr_type node) {
		std::pair<node_ptr_type, node_ptr_type> p = split(t, k);
		return join(p.first, node, p.second);
	}
    
    static node_ptr_type erase(node_ptr_type t, int64_t k) {
		std::pair<node_ptr_type, node_ptr_type> right = split(t, k + 1); // [k][1],[n-k-1]
		std::pair<node_ptr_type, node_ptr_type> left = split_last(right.first); // [k],[1]
		return merge(left.first, right.second); // [k][n-k-1]
	}
	
	static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == nullptr) return t;
		int64_t sz = Node::size(t->left);
		
		if(sz > k) return get(t->left, k);
		else if(sz < k) return get(t->right, k - sz - 1);
		else return t;
	}
    
    inline static node_ptr_type duplicate_node(node_ptr_type node) requires enable_path_copying {
		return (node ? std::make_shared<node_type>(*node) : nullptr);
	}
    
private:
    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        if (!t->right) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem;
            if constexpr (enable_path_copying)
                rem = duplicate_node(t->left);
            else
                rem = t->left;
            t->left = nullptr;
            t->right = nullptr;
            t->update();
            return {rem, t};
        }

        if constexpr (enable_path_copying) {
            auto [rem, last] = split_last(duplicate_node(t->right));
            return {join(duplicate_node(t->left), t, rem), last};
        }
        else {
            auto [rem, last] = split_last(t->right);
            return {join(t->left, t, rem), last};
        }
    }
    
    /*
    // 右回転: y の左子 x を新しい根にして返す
    //     y              x
    //    / \            / \
    //   x   C   --->   A   y
    //  / \                / \
    // A   B              B   C
    */
    inline static node_ptr_type rotate_right(node_ptr_type y) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type x = y->left;
        node_ptr_type b = x->right;

        y->left = b;
        x->right = y;

        y->update();
        x->update();
        return x;
    }
    
    /*
    // 左回転: x の右子 y を新しい根にして返す
    //   x                  y
    //  / \                / \
    // A   y     --->     x   C
    //    / \            / \
    //   B   C          A   B
    */
    inline static node_ptr_type rotate_left(node_ptr_type x) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type y = x->right;
        node_ptr_type b = y->left;

        x->right = b;
        y->left = x;

        x->update();
        y->update();
        return y;
    }
    
    inline static node_ptr_type balance(node_ptr_type tree) {
        if(tree == nullptr) return nullptr;
        
        node_ptr_type tl = tree->left;
        node_ptr_type tr = tree->right;
        std::int8_t bf = node_type::height(tl) - node_type::height(tr);
        
		if (bf == 2) {
            if (node_type::height(tl->left) - node_type::height(tl->right) < 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                tree->left = rotate_left(tl);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (node_type::height(tr->left) - node_type::height(tr->right) > 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                tree->right = rotate_right(tr);
            }
            return rotate_left(tree);
        }
        else {
            tree->update();
            return tree;
        }
    }
};

template <binary_tree_node_concept Node, bool EnablePathCopying>
class basic_persistent_avl_tree {
public:
    using node_type = Node;
    using node_ptr_type = std::int64_t;
    using key_type = node_type::key_type;
    static constexpr bool enable_path_copying = EnablePathCopying;
private:
    static constexpr auto& pool = node_type::pool_;
public:
    static node_ptr_type join(node_ptr_type tl, node_ptr_type node, node_ptr_type tr) {
        std::int8_t bf = pool[tl].height() - pool[tr].height();
		if (-1 <= bf && bf <= 1) {
            pool[node].left = tl;
            pool[node].right = tr;
            pool[node].update();
            return node;
		}
        else if (bf > 0) {
            pool[tl].right = join(duplicate_node(pool[tl].right), node, tr);
            return balance(tl);
		}
        else {
            pool[tr].left = join(tl, node, duplicate_node(pool[tr].left));
            return balance(tr);
		}
    }

    static std::pair<node_ptr_type, node_ptr_type> split(node_ptr_type node, int index) {
		if (node == 0) return {0, 0};
        
        // 子を独立させる
        node_ptr_type l = duplicate_node(pool[node].left);
        node_ptr_type r = duplicate_node(pool[node].right);
    
        // ルートにひとつに独立させる
        pool[node].left = 0;
        pool[node].right = 0;
        
		auto lsize = pool[l].size();
		if (index < lsize) {
			auto [tl, tr] = split(l, index);
			return {tl, join(tr, node, r)};
		}
        else if (index > lsize) {
			auto [tl, tr] = split(r, index - lsize - 1);
			return {join(l, node, tl), tr};
		} 
        else {
            return {l, join(0, node, r)};
        }
	}

    static node_ptr_type merge(node_ptr_type tl, node_ptr_type tr) {
        if(tl == 0) return tr;
        if(tr == 0) return tl;
        auto [tl2, mid] = split_last(tl);
        return join(tl2, mid, tr);
    }

    static node_ptr_type insert(node_ptr_type t, std::int64_t k, node_ptr_type node) {
		auto [l, r] = split(t, k);
		return join(l, node, r);
	}

    static node_ptr_type erase(node_ptr_type t, int64_t k) {
		auto right = split(t, k + 1); // [k][1],[n-k-1]
		auto left = split_last(right.first); // [k],[1]
		return merge(left.first, right.second); // [k][n-k-1]
	}

    static node_ptr_type get(node_ptr_type t, int64_t k) {
		if(t == 0) return t;
		int64_t sz = pool[pool[t].left].size();
		
		if(sz > k) return get(pool[t].left, k);
		else if(sz < k) return get(pool[t].right, k - sz - 1);
		else return t;
	}

    inline static node_ptr_type duplicate_node(node_ptr_type node) {
        if constexpr (enable_path_copying) {
            if(node == 0) return 0;
            node_ptr_type new_node = node_type::pool_.insert(node_type::pool_.get(node));
            return new_node;
        }
        else {
            return node;
        }
	}

public:
    inline static node_ptr_type rotate_left(node_ptr_type x) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type y = pool[x].right;
        node_ptr_type b = pool[y].left;

        pool[x].right = b;
        pool[y].left = x;

        pool[x].update();
        pool[y].update();
        return y;
    }

    inline static node_ptr_type rotate_right(node_ptr_type y) {
        // 帰りがけに見ているだけなので多分コピー不要
        node_ptr_type x = pool[y].left;
        node_ptr_type b = pool[x].right;

        pool[y].left = b;
        pool[x].right = y;

        pool[y].update();
        pool[x].update();
        return x;
    }

    inline static node_ptr_type balance(node_ptr_type tree) {
        if(tree == 0) return 0;
        
        node_ptr_type tl = pool[tree].left;
        node_ptr_type tr = pool[tree].right;
        std::int8_t bf = pool[tl].height() - pool[tr].height();

		if (bf == 2) {
            if (pool[tl].balance_factor() < 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                pool[tree].left = rotate_left(tl);
            }
            return rotate_right(tree);
        }
        else if (bf == -2) {
            if (pool[tr].balance_factor() > 0) {
                // 帰りがけに見ているだけなので多分コピー不要
                pool[tree].right = rotate_right(tr);
            }
            return rotate_left(tree);
        }
        else {
            pool[tree].update();
            return tree;
        }
    }

    static std::pair<node_ptr_type, node_ptr_type> split_last(node_ptr_type t) {
        if (pool[t].right == 0) {
            // t 自身が最大要素。左子 t->left がそのまま残りの木になる
            node_ptr_type rem = duplicate_node(pool[t].left);
            pool[t].left = 0;
            pool[t].right = 0;
            pool[t].update();
            return {rem, t};
        }

        auto [rem, last] = split_last(duplicate_node(pool[t].right));
        return {join(duplicate_node(pool[t].left), t, rem), last};
    }
};

template <class T>
using avl_tree = basic_avl_tree<avl_tree_node<T>, false>;

template <monoid_concept M>
using foldable_avl_tree = basic_avl_tree<foldable_avl_tree_node<M>, false>;

template <class T>
using persistent_avl_tree = basic_persistent_avl_tree<persistent_avl_tree_node<T>, true>;

template <monoid_concept M>
using persistent_foldable_avl_tree = basic_avl_tree<persistent_foldable_avl_tree_node<M>, true>;

} // namespace stk
