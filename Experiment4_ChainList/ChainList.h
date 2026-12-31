#pragma once
#include <algorithm>
#include <vector>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;

// 链表节点
template <typename T>
struct ListNode
{
    int val;
    ListNode<T>* next;
    ListNode() = default;
    ListNode(int v = 0, ListNode<T>* nxt = nullptr) : val(v), next(nxt) {}
};


// 合并
template <typename T>
ListNode<T>* merge(ListNode<T>* n1, ListNode<T>* n2) {
    ListNode<T>* dummy = new ListNode<T>(0);
    ListNode<T>* cur = dummy;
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
    ListNode<T>* head = dummy->next;
    delete dummy;
    return head;
}
// Time : O(n), n为len(链表1)+len(链表2)
// Memo : O(1)

// 链表归并排序
template <typename T>
ListNode<T>* sortList(ListNode<T>* p) {
    if (!p || !p->next) {
        return p;
    }
    ListNode<T>* slow = p, *fast = p->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode<T>* mid = slow->next;
    slow->next = nullptr;
    ListNode<T>* left = sortList(p);
    ListNode<T>* right = sortList(mid);
    p = merge(left, right);
    return p;
}
// Time : O(nlogn)
// Memo : O(logn)

// 链表定义
template <typename T>
class ChainList
{
private:
    ListNode<T>* head = nullptr; // 链表头节点
    int listSize = 0;
public:
    ChainList(ListNode<T>* _head = nullptr, int _listSize = 0) : head(_head), listSize(_listSize) {}
    
    // 数组转链表
    ChainList(int *arr, int n) : head(nullptr), listSize(n) {
        if (n < 0) {
            throw invalid_argument("the listSize must >= 0!");
        }
        if (n == 0){
            return;
        }
        head = new ListNode<T>(arr[0]);
        ListNode<T>* cur = head;
        for (int i = 1; i < n; i++) {
            cur->next = new ListNode<T>(arr[i]);
            cur = cur->next;
        }
    }
    // O(arrSize)

    // 复制构造采用深拷贝
    ChainList(const ChainList<T>& other) : head(nullptr), listSize(other.listSize) {
        if (other.head == nullptr) {
            return;
        }
        ListNode<T>* copied = other.head;
        head = new ListNode<T>(copied->val);
        ListNode<T>* cur = head;
        copied = copied->next;
        while (copied) {
            cur->next = new ListNode<T>(copied->val);
            copied = copied->next;
            cur = cur->next;
        }
    }
    // O(listSize)

    ~ChainList() {
        clear();
    }

    void insert(int idx, T val);
    void push_front(T val) { insert(0, val); } // 头插封装
    bool erase(T val);
    void reverse();
    void sort();
    int find(T val);
    int output();
    int size() {
        return listSize;
    }
    void clear();
    
    class iterator;

    iterator begin();
    iterator end();

    // 扩展: 箱子排序
    T maxOfRange();
    void binSortByFront(int range);  // 程序 6-17，分配和收集都用头插
    void binSort();                  // 自动取最大值作为 range
    void binSort(int range);         // 程序 6-18，直接重连节点
    void radixSort(int r = 10, ostream* trace = nullptr);

private:
    void checkRange(int range) const;
    void binPass(size_t count, long long divisor);
};

// 链表迭代器（基础款）
template <typename T>
class ChainList<T>::iterator
{
private:
    ListNode<T>* node;
    // 添加安全性检查来避免空指针解引用
    void check() const {
        if (node == nullptr) {
            throw out_of_range("链表迭代器已到末尾！");
        }
    }
public:
    iterator(ListNode<T>* node) : node(node) {}

    int& operator*() { check(); return node->val; }
    ListNode<T>* operator->() { check(); return node; }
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

template <typename T>
typename ChainList<T>::iterator ChainList<T>::begin()  {
    return head;
}
template <typename T>
typename ChainList<T>::iterator ChainList<T>::end() {
    return nullptr;
}


// 1.插入
template <typename T>
void ChainList<T>::insert(int idx, T val) {
    if (idx < 0 || idx > listSize) {
        ostringstream os;
        os << "The idx must be >= 0 && <= " << listSize << endl;
        throw invalid_argument(os.str());
    }

    if (idx == 0) {
        ListNode<T>* newNode = new ListNode<T>(val, head);
        head = newNode;
        listSize++;
        return;
    }
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;
    for (int i = 0; i < idx; i++) {
        pre = cur;
        cur = cur->next;
    }
    ListNode<T>* newNode = new ListNode<T>(val, cur);
    pre->next = newNode;
    listSize++;
}

// 2.删除
template <typename T>
bool ChainList<T>::erase(T val) {
    // 头节点单独判断
    if (head && head->val == val) {
        ListNode<T>* old = head;
        head = head->next;
        delete old;
        listSize--;
        return true;
    }
    
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;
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
template <typename T>
void ChainList<T>::reverse() {
    if (listSize <= 1) return;
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = head;

    while (cur) {
        ListNode<T>* tmp = cur->next;
        cur->next = pre;
        pre = cur;
        cur = tmp;
    }

    head = pre;
}

// 4.查找（返回元素索引）
template <typename T>
int ChainList<T>::find(T val) {
    ListNode<T>* cur = head;
    int idx = 0;
    while (cur && cur->val != val) {
        cur = cur->next;
        idx++;
    }
    if (idx == listSize) return -1;
    return idx;
}

// 5.输出（异或求和）
template <typename T>
int ChainList<T>::output() {
    ChainList<T>::iterator it(head);
    int ans = 0;
    for (int i = 0; i < listSize; i++, it++) {
        ans += i ^ (*it);
    }
    return ans;
}


// 清空
template <typename T>
void ChainList<T>::clear() {
    ListNode<T>* cur = head;
    while (cur) {
        ListNode<T>* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    listSize = 0;
}

// 排序
template <typename T>
void ChainList<T>::sort() {
    head = sortList(head);
}

template <typename T>
T ChainList<T>::maxOfRange() {
    ListNode<T>* cur = head;
    T res = 0;
    while (cur) {
        res = max(res, cur->val);
        cur = cur->next;
    }
    return res;
}

// 第 6 章 6.5.1、6.5.2。原 ListNode<T>::val 是 int，以下按非负整数升序排序。
// range 是最大允许值（含），所以有 range + 1 个箱子。先检查，再改动链表。
template <typename T>
void ChainList<T>::checkRange(int range) const {
    if (range < 0) throw invalid_argument("range must be nonnegative");
    for (auto p = head; p; p = p->next)
        if (p->val < 0 || p->val > range)
            throw out_of_range("key outside [0, range]");
}

// 方法一，课件第 44–46 页。时间 Θ(n + range + 1)，箱子和临时节点占 O(n + range + 1)。
template <typename T>
void ChainList<T>::binSortByFront(int range) {
    checkRange(range);
    vector<ChainList<T>> bin(static_cast<size_t>(range) + 1);

    // 分配。课本 erase(0) 按下标删，本类 erase(x) 按值删。
    // x 正是首元素，故第一次比较就命中，删除仍为 O(1)。
    while (head) {
        int x = head->val;
        bin[x].push_front(x);
        erase(x);
    }

    // 收集。大箱先出，小箱后插到表头，最终升序。同箱两次逆序，恢复原顺序。
    for (int j = range; j >= 0; --j) {
        while (bin[j].head) {
            int x = bin[j].head->val;
            push_front(x);
            bin[j].erase(x);
        }
    }
}

// 方法二，课件第 47–50 页。用 vector 管理两个指针数组，节点仍归原链表所有。
template <typename T>
void ChainList<T>::binSort() {
    binSort(maxOfRange());
}

template <typename T>
void ChainList<T>::binSort(int range) {
    checkRange(range);
    // x / 1 % (range + 1) == x，按整个数分箱。
    binPass(static_cast<size_t>(range) + 1, 1);
}

// 一趟稳定箱子排序。时间 Θ(n + count)，辅助空间 Θ(count)，listSize 不变。
template <typename T>
void ChainList<T>::binPass(size_t count, long long divisor) {
    vector<ListNode<T>*> bottom(count, nullptr); // 箱首
    vector<ListNode<T>*> top(count, nullptr);    // 箱尾

    // 分配。先保存原链的后继，再断开当前节点，尾插保证同箱先来先出。
    while (head) {
        auto p = head;
        head = head->next;
        p->next = nullptr;
        size_t b = (p->val / divisor) % count;
        if (!bottom[b])
            bottom[b] = p;
        else
            top[b]->next = p;
        top[b] = p;
    }

    // 收集。y 指向已收集部分的尾节点，每接入一个非空箱都要更新。
    ListNode<T>* y = nullptr;
    for (size_t b = 0; b < count; ++b) {
        if (!bottom[b]) continue;
        if (!y) head = bottom[b];
        else y->next = bottom[b];
        y = top[b];
    }
    // 分配时已断开每个节点，最后一个箱尾的 next 自然为 nullptr。
}

// 低位优先基数排序，课件第 52–55 页、课本图 6-9。
// r 是箱子个数，位值依次为 1, r, r², ...。不足的高位自动视为 0。
// d 位时耗时 Θ(d(n + r))，辅助空间 Θ(r)。若 r=n 且 d 为常数，耗时 Θ(n)。
template <typename T>
void ChainList<T>::radixSort(int r, ostream* trace) {
    if (r < 2) throw invalid_argument("radix must be at least 2");
    if (!head) return;
    int largest = maxOfRange();
    checkRange(largest);
    long long divisor = 1;
    do {
        // 十进制例：216 在前三趟的箱号依次是 6、1、2。
        // 每趟必须稳定，才能保留当前位相同的元素已经排好的低位顺序。
        binPass(r, divisor);
        if (trace) {
            *trace << "位值 " << divisor << "  ";
            for (int x : *this) *trace << x << ' ';
            *trace << '\n';
        }
        if (divisor > largest / r) break; // 乘之前检查，避免溢出
        divisor *= r;
    } while (true);
}
