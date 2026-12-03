// 前序遍历要求以递归方式实现，中序遍历、后序遍历要求以非递归方式实现。

#include <iostream>
// #include <stdexcept>
#include "my_queue.h"
#include "my_stack.h"
using namespace std;

template<typename T>
struct TreeNode
{
    T val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(T v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(v), left(l), right(r) {}
};

template<typename T>
class BinaryTree
{
private:
    TreeNode<T>* root;
    int treeSize = 0;
    void pre_dfs(TreeNode<T>* node) {
        if (!node) return;
        cout << node->val << " ";
        pre_dfs(node->left);
        pre_dfs(node->right);
    }
    void release(TreeNode<T>* node) {
        if (!node) return;
        if (node->left) release(node->left);
        if (node->right) release(node->right);
        delete node;
    }
public:
    BinaryTree(TreeNode<T>* _root, int _treeSize) : root(_root), treeSize(_treeSize) {}
    BinaryTree(int n) : treeSize(n) {
        root = new TreeNode<T>(1);
        TreeNode<T>** arr = new TreeNode<T>*[n + 1];
        int l, r;
        arr[1] = root;
        for (int i = 1; i <= n; i++) {
            cin >> l >> r;
            if (l != -1) {
                arr[l] = new TreeNode<T>(l);
                arr[i]->left = arr[l];
            }
            if (r != -1) {
                arr[r] = new TreeNode<T>(r);
                arr[i]->right = arr[r];
            }
        }     
    }
    ~BinaryTree() {
        release(root);
    }
    void layer_order();
    void pre_order() { pre_dfs(root); cout << "\n"; }
    void in_order();
    void post_order();
    void all_height();
    void all_quantity();
};

// 层次遍历
template<typename T>
void BinaryTree<T>::layer_order() {
    my_queue<TreeNode<T>*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode<T>* cur = q.front();
        q.pop();
        cout << cur->val << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    cout << "\n";
}

// 中序遍历
template<typename T>
void BinaryTree<T>::in_order() {
    TreeNode<T>* node = root;
    my_stack<TreeNode<T>*> stk;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        cout << peek->val << " ";
        if (peek->right) {
            node = peek->right;
        }
        stk.pop();
    }
    cout << "\n";
}

// 后序遍历
template<typename T>
void BinaryTree<T>::post_order() {
    TreeNode<T>* node = root;
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            cout << peek->val << " ";
            last_visited = peek;
            stk.pop();
        }
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::all_height() {
    int* h = new int [treeSize + 1] {};
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* node = root;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            if (peek->left && peek->right) h[peek->val] = max(h[peek->left->val], h[peek->right->val]) + 1;
            else if (peek->left) h[peek->val] = h[peek->left->val] + 1;
            else if (peek->right) h[peek->val] = h[peek->right->val] + 1;
            else h[peek->val] = 1;
            last_visited = peek;
            stk.pop();
        }
    }

    for (int i = 1; i <= treeSize; i++) {
        cout << h[i] << " ";
    }
    cout << "\n";
}

template<typename T>
void BinaryTree<T>::all_quantity() {
    int* q = new int [treeSize + 1] {};
    my_stack<TreeNode<T>*> stk;
    TreeNode<T>* node = root;
    TreeNode<T>* last_visited = nullptr;
    while (node || !stk.empty()) {
        while (node) {
            stk.push(node);
            node = node->left;
        }
        TreeNode<T>* peek = stk.top();
        if (peek->right && peek->right != last_visited) {
            node = peek->right;
        } else {
            if (peek->left && peek->right) q[peek->val] = q[peek->left->val] + q[peek->right->val] + 1;
            else if (peek->left) q[peek->val] = q[peek->left->val] + 1;
            else if (peek->right) q[peek->val] = q[peek->right->val] + 1;
            else q[peek->val] = 1;
            last_visited = peek;
            stk.pop();
        }
    }

    for (int i = 1; i <= treeSize; i++) {
        cout << q[i] << " ";
    }
    cout << "\n";
}