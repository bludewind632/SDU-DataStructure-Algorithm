// 霍夫曼编码
#include <iostream>
#include <stdexcept>
#include <string>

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
    newNode->left = copy(node->left);
    newNode->right = copy(node->right);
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
    // 移动构造和移动赋值
    BinaryTree(BinaryTree<T>&& other) noexcept 
        : root(other.root), treeSize(other.treeSize) {
        other.root = nullptr; other.treeSize = 0;
    }
    BinaryTree<T>& operator= (BinaryTree<T>&& other)  noexcept {
        if (this == &other) return *this;
        release(root);
        root = other.root;
        treeSize = other.treeSize;
        other.root = nullptr;
        other.treeSize = 0;
        return *this;
    }
    ~BinaryTree() {
        release(root);
        root = nullptr;
        treeSize = 0;
    }
    int size() const { return treeSize; }
};

template <typename T>
class minHeap
{
private:
    T* heap;
    int heapSize; // 数组首位置为空，heapSize最小为1
    int heapCapacity;
    void resize() {
        T* tmp = heap;
        heapCapacity *= 2;
        heap = new T[heapCapacity] {};
        for (int i = 1; i <= heapSize; i++) {
            heap[i] = move(tmp[i]);
        }
        delete[] tmp;
    }
public:
    minHeap(int capacity = 50) : heapCapacity(capacity), heapSize(0) {
        heap = new T[heapCapacity];
    }
    ~minHeap() {
        delete[] heap;
        heapSize = 0;
    }
    void push(T&& val);
    void pop_heap();
    T& top() {
        if (heapSize == 0) throw domain_error("堆内没有元素！");
        return heap[1];
    }
    const T& top() const {
        if (heapSize == 0) throw domain_error("堆内没有元素！");
        return heap[1];
    }
    bool empty() { return heapSize == 0; }
    int size() const { return heapSize; }
};

template <typename T>
void minHeap<T>::push(T&& val) {
    if (heapSize == heapCapacity - 1) resize();
    int cur_idx = ++heapSize;
    while (cur_idx != 1 && heap[cur_idx / 2] > val) {
        heap[cur_idx] = move(heap[cur_idx / 2]);
        cur_idx /= 2;
    }
    heap[cur_idx] = move(val);
}

template <typename T>
void minHeap<T>::pop_heap() {
    if (heapSize == 0) {
        throw domain_error("堆内没有元素！");
    }
    if (heapSize == 1) {
        heap[1].~T();
        heapSize = 0;
        return;
    }
    T val = move(heap[heapSize--]);
    int cur_idx = 1, child_idx = 2;
    while (child_idx <= heapSize) {
        if (child_idx < heapSize && heap[child_idx] > heap[child_idx + 1]) {
            child_idx++;
        }
        if (val < heap[child_idx]) {
            break;
        }
        heap[cur_idx] = move(heap[child_idx]);
        cur_idx = child_idx;
        child_idx *= 2;
    }
    heap[cur_idx] = move(val);
}

template <typename T>
struct HuffmanNode {
    int weight;
    BinaryTree<T> tree;
    HuffmanNode(int w = 0) : weight(w) {}
    HuffmanNode(HuffmanNode<T>& left, HuffmanNode<T>& right) : weight(left.weight + right.weight), tree(left.tree, right.tree) {}
    // 类型转换运算符重载
    operator T() const { return weight; }
};

template <typename T>
HuffmanNode<T> buildHuffmanTree(int* rate, int n, int& wpl) {
    minHeap<HuffmanNode<T>> hp;
    for (int i = 0; i < n; i++) {
        if (rate[i] != 0) {
            hp.push(HuffmanNode<T>(rate[i]));
        }
    }
    while (hp.size() > 1) {
        HuffmanNode<T> node1 = move(hp.top());
        hp.pop_heap();
        HuffmanNode<T> node2 = move(hp.top());
        hp.pop_heap();
        HuffmanNode<T> newNode(node1, node2);
        wpl += newNode.weight;
        hp.push(move(newNode));
    }
    return move(hp.top());
}

int main() {
    string s = "";
    cin >> s;
    int rate[26] {};
    for (int i = 0; i < s.size(); i++) {
        rate[s[i] - 'a']++;
    }
    int kinds = 0;
    for (int i = 0; i < 26; i++) {
        if (rate[i] != 0) kinds++;
    }
    if (kinds == 0) {
        cout << 0 << "\n";
        return 0;
    } else if (kinds == 1) {
        cout << s.size() << "\n";
        return 0;
    }
    int wpl = 0;
    buildHuffmanTree<int>(rate, 26, wpl);
    cout << wpl << "\n";
    return 0;
}