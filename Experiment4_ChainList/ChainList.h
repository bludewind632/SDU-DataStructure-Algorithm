#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;

// 链表节点
struct ListNode
{
    int val;
    ListNode* next;
    ListNode() = default;
    ListNode(int v = 0, ListNode* nxt = nullptr) : val(v), next(nxt) {}
};


// 合并
ListNode* merge(ListNode* n1, ListNode* n2) {
    ListNode* dummy = new ListNode(0);
    ListNode* cur = dummy;
    while (n1 && n2) {
        if (n1->val < n2->val) {
            cur->next = n1;  
            n1 = n1->next;
            cur = cur->next;
        } else{
            cur->next = n2;
            n2 = n2->next;
            cur = cur->next;
        }
    }

    if (!n1) {
        cur->next = n2;
    } else {
        cur->next = n1;
    }
    ListNode* head = dummy->next;
    delete dummy;
    return head;
}
// Time : O(n), n为len(链表1)+len(链表2)
// Memo : O(1)

// 归并排序
ListNode* sortList(ListNode* head) {
    if (!head || !head->next) {
        return head;
    }
    ListNode* slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* mid = slow->next;
    slow->next = nullptr;
    ListNode* left = sortList(head);
    ListNode* right = sortList(mid);
    head = merge(left, right);
    return head;
}
// Time : O(nlogn)
// Memo : O(logn)

// 链表定义
class ChainList
{
private:
    ListNode* head = nullptr; // 链表头节点
    int listSize = 0;
public:
    ChainList(ListNode* _head, int _listSize) : head(_head), listSize(_listSize) {}
    
    // 数组转链表
    ChainList(int *arr, int n) : head(nullptr), listSize(n) {
        if (n < 0) {
            throw invalid_argument("the listSize must >= 0!");
        }
        if (n == 0){
            return;
        }
        head = new ListNode(arr[0]);
        ListNode* cur = head;
        for (int i = 1; i < n; i++) {
            cur->next = new ListNode(arr[i]);
            cur = cur->next;
        }
    }
    // O(arrSize)

    // 复制构造采用深拷贝
    ChainList(const ChainList& other) : head(nullptr), listSize(other.listSize) {
        if (other.head == nullptr) {
            return;
        }
        ListNode* copied = other.head;
        head = new ListNode(copied->val);
        ListNode* cur = head;
        copied = copied->next;
        while (copied) {
            cur->next = new ListNode(copied->val);
            copied = copied->next;
            cur = cur->next;
        }
    }
    // O(listSize)

    ~ChainList() {
        clear();
    }

    void insert(int idx, int val);
    bool erase(int val);
    void reverse();
    void sort();
    int find(int val);
    int output();
    int size() {
        return listSize;
    }
    void clear();
    
    class iterator;

    iterator begin();
    iterator end();
};

// 链表迭代器（基础款）
class ChainList::iterator
{
private:
    ListNode* node;
    // 添加安全性检查来避免空指针解引用
    void check() const {
        if (node == nullptr) {
            throw out_of_range("链表迭代器已到末尾！");
        }
    }
public:
    iterator(ListNode* node) : node(node) {}

    int& operator*() { check(); return node->val; }
    ListNode* operator->() { check(); return node; }
    // it->val这个部分被解析成了(it.operator->())->val
    // int* operator->() { return &node->val; } This is wrong!

    iterator& operator++() {
        check();
        node = node->next;
        return *this;
    }
    iterator operator++(int) {
        auto old = *this;
        ++(*this);
        return old;
    }
    
    bool operator==(const iterator& other) const {
        return node == other.node;
    }
    bool operator!=(const iterator& other) const {
        return node != other.node;
    }
};

ChainList::iterator ChainList::begin()  {
    return head;
}
ChainList::iterator ChainList::end() {
    return nullptr;
}


// 1.插入
void ChainList::insert(int idx, int val) {
    if (idx < 0 || idx > listSize) {
        ostringstream os;
        os << "The idx must be >= 0 && <= " << listSize << endl;
        throw invalid_argument(os.str());
    }

    if (idx == 0) {
        ListNode* newNode = new ListNode(val, head);
        head = newNode;
        listSize++;
        return;
    }
    ListNode* pre = nullptr;
    ListNode* cur = head;
    for (int i = 0; i < idx; i++) {
        pre = cur;
        cur = cur->next;
    }
    ListNode* newNode = new ListNode(val, cur);
    pre->next = newNode;
    listSize++;
}

// 2.删除
bool ChainList::erase(int val) {
    // 头节点单独判断
    if (head && head->val == val) {
        ListNode* old = head;
        head = head->next;
        delete old;
        listSize--;
        return true;
    }
    
    ListNode* pre = nullptr;
    ListNode* cur = head;
    while (cur && cur->val != val) {
        pre = cur;
        cur = cur->next;
    }
    if (!cur) {
        return false;
    }
    pre->next = cur->next;
    delete cur;
    listSize--;
    return true;
}

// 3.反转
void ChainList::reverse() {
    if (listSize <= 1) return;
    ListNode* pre = nullptr;
    ListNode* cur = head;

    while (cur) {
        ListNode* tmp = cur->next;
        cur->next = pre;
        pre = cur;
        cur = tmp;
    }

    head = pre;
}

// 4.查找（返回元素索引）
int ChainList::find(int val) {
    ListNode* cur = head;
    int idx = 0;
    while (cur && cur->val != val) {
        cur = cur->next;
        idx++;
    }
    if (idx == listSize) return -1;
    return idx;
}

// 5.输出（异或求和）
int ChainList::output() {
    ChainList::iterator it(head);
    int ans = 0;
    for (int i = 0; i < listSize; i++, it++) {
        ans += i ^ (*it);
    }
    return ans;
}


// 清空
void ChainList::clear() {
    ListNode* cur = head;
    while (cur) {
        ListNode* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    listSize = 0;
}

// 排序
void ChainList::sort() {
    head = sortList(head);
}