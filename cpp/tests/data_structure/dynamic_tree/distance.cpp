#include "stk/data_structure/dynamic_tree/splay_top_tree.hpp"

int main() {
    using namespace stk;

    splay_top_tree<weighted_distance_top_tree_node> tree(5);

    assert(tree.distance(0, 3) == -1);
    
    tree.link(0, 1, 3);
    auto e = tree.link(1, 2, 5);
    tree.link(2, 3, 2);
    tree.link(1, 4, 7);

    assert(tree.distance(0, 3) == 10);
    assert(tree.distance(0, 4) == 10);

    tree.set_edge(e, 10);

    assert(tree.distance(0, 3) == 15);
}
