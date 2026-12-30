// 扩展: 循环链表
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
struct ListNode
{
    T val;
    ListNode* next;
    ListNode() = default;
    ListNode(T v = 0, ListNode* nxt = nullptr) : val(v), next(nxt) {}
};

// 带头结点的循环链表
template <typename T>
class CircularList
{
private:
    ListNode<T>* sentinel = nullptr; // 哨兵节点
    ListNode<T>* head = nullptr;
public:
    CircularList() {
        sentinel = new ListNode<T>();
        sentinel->next = sentinel;
        listSize = 0;
    }
    int find(T val) {
        
    }
};