#include <stdexcept>

#include "LinearList.h"

using std::invalid_argument;

template<typename T>
struct Node
{
    T val;
    Node* next;
    Node() = default;
    Node(T v) : val(v), next(nullptr) {}
    Node(T v, Node* nxt) : val(v), next(nxt) {}
};

template<typename T>
class LinkedList : public LinearList
{
public:
    LinkedList(int initialSize = 10);
    LinkedList(const LinkedList<T>& other) {};
    ~LinkedList() {};


protected:
    bool checkIndex(const int& indexOfNode) {
        return (indexOfNode >= 0 && indexOfNode < listSize);
    }
    Node<T>* head;
    size_t listSize;
};


template<typename T>
LinkedList<T>::LinkedList(int initialSize = 10) {
    if (initialSize < 1) {
        throw invalid_argument("The initialSize have to be > 0!");
    }
    listSize = (size_t)initialSize;
    head = nullptr;
}

template<typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) {
    listSize = other.listSize;
    if (listSize == 0) {
        head = nullptr;
        return;
    }
    Node<T>* source = other.head;
    head = new Node(source->val);
    Node<T>* cur = head;
    source = source->next;
    while (source) {
        cur->next = new Node(source->val);
        cur = cur->next;
        source = source->next;
    }
    cur->next = nullptr;
}

// 我想死, 我太菜了