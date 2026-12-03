// 霍夫曼编码
#include <iostream>
#include <stdexcept>
#include <string>
#include "my_minHeap.h"
#include "my_BinaryTree.h"

using namespace std;

template <typename T>
struct HuffmanNode {
    int weight;
    BinaryTree<T> tree;
    HuffmanNode(int w = 0) : weight(w) {}
    HuffmanNode(HuffmanNode<T>& left, HuffmanNode<T>& right) {
        weight = left.weight + right.weight;
        BinaryTree<T> newTree(left.tree, right.tree);
    }
    // 类型转换运算符重载
    operator T() const { return weight; }
};

template <typename T>
HuffmanNode<T> buildHuffmanTree(int* rate, int n, int& wpl) {
    minHeap<HuffmanNode<T>> hp;
    for (int i = 0; i < n; i++) {
        if (rate[i] != 0) {
            HuffmanNode<T> newNode(rate[i]);
            hp.push_heap(newNode);
        }
    }+
    while (hp.size() > 1) {
        HuffmanNode<T> node1 = hp.top();
        hp.pop();
        HuffmanNode<T> node2 = hp.top();
        hp.pop();
        HuffmanNode<T> newNode(node1, node2);
        wpl += newNode.weight;
        hp.push(newNode);
    }
    return hp.top();
}

int main() {
    string s = "";
    cin >> s;
    int rate[26] {};
    for (int i = 0; i < s.size(); i++) {
        rate[s[i] - 'a']++;
    }
    int wpl = 0;
    buildHuffmanTree<int>(rate, 26, wpl);
    cout << wpl << "\n";
    return 0;
}