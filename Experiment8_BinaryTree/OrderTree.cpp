#include "BinaryTree.h"

using namespace std;

// 根据前序遍历和中序遍历先建树后遍历
TreeNode<int>* buildTree(int* pre_order, int* in_order, int n) {
    if (n == 0) return nullptr;
    TreeNode<int>* root = new TreeNode<int>(pre_order[0]);
    my_stack<TreeNode<int>*> stk;
    stk.push(root);
    int inorder_index = 0;
    for (int i = 1; i < n; i++) {
        TreeNode<int>* node = new TreeNode<int>(pre_order[i]);
        TreeNode<int>* peek = stk.top();
        if (peek->val != in_order[inorder_index]) {
            peek->left = node;
        } else {
            while (!stk.empty() && stk.top()->val == in_order[inorder_index]) {
                peek = stk.top();
                stk.pop();
                inorder_index++;
            }
            peek->right = node;
        }
        stk.push(node);
    }
    return root;
}

int main() {
    int n = 0;
    cin >> n;
    int* pre_order = new int[n] {};
    int* in_order = new int[n] {};
    for (int i = 0; i < n; i++) {
        cin >> pre_order[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> in_order[i];
    }
    TreeNode<int>* root = buildTree(pre_order, in_order, n);
    BinaryTree<int> tree(root, n);
    tree.post_order();
}