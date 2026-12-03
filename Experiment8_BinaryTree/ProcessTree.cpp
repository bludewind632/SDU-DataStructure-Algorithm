#include "BinaryTree.h"

using namespace std;


int main() {
    int n = 0;
    cin >> n;
    BinaryTree<int> tree(n);
    tree.pre_order();
    tree.in_order();
    tree.post_order();
    tree.layer_order();
    tree.all_quantity();
    tree.all_height();
    return 0;
}