#include <iostream>
#include <stdexcept>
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
template <typename T>
TreeNode<T>* copy(TreeNode<T>* node) {
    if (!node) return nullptr;
    TreeNode<T>* newNode = new TreeNode<T>(node->val);
    copy(node->left);
    copy(node->right);
    return newNode;
}

template<typename T>
class BinaryTree
{
private:
    TreeNode<T>* root;
    int treeSize = 0;
    void release(TreeNode<T>* node) {
        if (!node) return;
        release(node->left);
        release(node->right);
        delete node;
    }
public:
    BinaryTree(TreeNode<T>* _root = nullptr, int _treeSize = 0) : root(_root), treeSize(_treeSize) {}
    BinaryTree(BinaryTree<T>& left, BinaryTree<T>& right) {
        root = new TreeNode<T>(0, left.root, right.root);
        treeSize = left.treeSize + right.treeSize + 1;
        left.root = nullptr; left.treeSize = 0;
        right.root = nullptr; right.treeSize = 0;
    }
    BinaryTree(const BinaryTree<T>& other) : root(copy(other.root)), treeSize(other.treeSize) {} 
    BinaryTree<T>& operator= (const BinaryTree<T>& other) {
        if (this == &other) return *this;
        // copy-and-swap策略
        BinaryTree<T> tmp(other);
        swap(root, tmp.root);
        swap(treeSize, tmp.treeSize);
        return *this;
    }
    ~BinaryTree() {
        release(root);
    }
    int size() const { return treeSize; }
};