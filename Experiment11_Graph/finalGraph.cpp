// 图论基础
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class my_queue
{
private:
    T* que;
    int queLength;
    int idx_front, idx_back;
    // idx_front指向首元素的前一个位置
    // idx_back指向末尾元素所在位置
    void resize() {
        // 队列长度为queLength - 1时为满队列
        T* newQue = new T[queLength * 2];
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            // 没有形成环
            copy(que + start, que + idx_back + 1, newQue);
        } else {
            // 形成环
            copy(que + start, que + queLength, newQue);
            copy(que, que + idx_back + 1, newQue + queLength - start);
        }
        idx_front = 2 * queLength - 1;
        idx_back = queLength - 2;
        queLength *= 2;
        delete[] que;
        que = newQue;
    }
public:
    my_queue(int _queLength = 50) : queLength(_queLength), idx_front(0), idx_back(0) {
        que = new T[queLength];
    }
    ~my_queue() {
        delete[] que;
        queLength = 0;
        idx_front = 0; idx_back = 0;
    }
    my_queue(const my_queue<T>& other) : queLength(other.queLength) {
        que = new T[queLength];
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        if (idx_front == idx_back) return;
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            for (int i = start; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        } else {
            for (int i = start; i < queLength; i++) {
                que[i] = other.que[i];
            }
            for (int i = 0; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        }
    }
    my_queue& operator= (const my_queue<T>& other) {
        if (this == &other) {
            return *this;
        }
        queLength = other.queLength;
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        T* newQue = new T[queLength];
        if (idx_front != idx_back) {
            int start = (idx_front + 1) % queLength;
            if (start <= idx_back) {
                for (int i = start; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            } else {
                for (int i = start; i < queLength; i++) {
                    newQue[i] = other.que[i];
                }
                for (int i = 0; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            }
        }
        delete[] que;
        que = newQue;
        return *this;
    }
    int size() {
        if (idx_front < idx_back) {
            return idx_back - idx_front;
        } else {
            return idx_back + queLength - idx_front;
            // (idx_back + 1) + (queLength - idx_front - 1);
        }
    }
    bool empty() { return idx_front == idx_back; }
    T& front() { return que[(idx_front + 1) % queLength]; }
    T& back() {return que[idx_back]; }
    const T& front() const { return que[(idx_front + 1) % queLength]; }
    const T& back() const {return que[idx_back]; }
    void push(T val) {
        if ((idx_back + 1) % queLength == idx_front) {
            resize();
        }
        idx_back = (idx_back + 1) % queLength;
        que[idx_back] = val;
    }
    void pop() {
        if (idx_front == idx_back) {
            throw domain_error("队列不能为空！");
        }
        idx_front = (idx_front + 1) % queLength;
        que[idx_front].~T();
    }
};

template <typename T>
struct ListNode {
    T val;
    ListNode* next;
    ListNode(T v = 0, ListNode* nxt = nullptr) : val(v), next(nxt) {}
};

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
template <typename T>
ListNode<T>* sortList(ListNode<T>* head) {
    if (!head || !head->next) {
        return head;
    }
    ListNode<T>* slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode<T>* mid = slow->next;
    slow->next = nullptr;
    ListNode<T>* left = sortList(head);
    ListNode<T>* right = sortList(mid);
    head = merge(left, right);
    return head;
}

template <typename T>
class Graph 
{
private:
    int node_count = 0;
    int edge_count = 0;
    ListNode<T>** list;
    int start_node = 0, end_node = 0;
    bool* vis;
    void refresh() {
        fill(vis + 1, vis + node_count + 1, false);
    }
    void sort() {
        for (int i = 1; i <= node_count; i++) {
            list[i] = sortList(list[i]);
        }
    }
    void dfs(T s) {
        vis[s] = true;
        cout << s << " ";
        ListNode<T>* node = list[s];
        while (node) {
            if (!vis[node->val]) {
                dfs(node->val);
            }
            node = node->next;
        }
        return;
    }
    void dfs_clean(T s) {
        vis[s] = true;
        ListNode<T>* node = list[s];
        while (node) {
            if (!vis[node->val]) {
                dfs_clean(node->val);
            }
            node = node->next;
        }
    }
    void bfs(T t) {
        my_queue<T> q;
        q.push(t);
        cout << t << " ";
        vis[t] = true;
        while (!q.empty()) {
            T node = move(q.front());
            q.pop();
            ListNode<T>* neighbor = list[node];
            while (neighbor) {
                T nxt_node = neighbor->val;
                if (!vis[nxt_node]) {
                    cout << nxt_node << " ";
                    vis[nxt_node] = true;
                    q.push(nxt_node);
                }
                neighbor = neighbor->next;
            }
        }
    }
    void bfs_clean(T t) {
        my_queue<T> q;
        q.push(t);
        while (!q.empty()) {
            T node = move(q.front());
            q.pop();
            ListNode<T>* neighbor = list[node];
            while (neighbor) {
                T nxt_node = neighbor->val;
                if (!vis[nxt_node]) {
                    vis[nxt_node] = true;
                    q.push(nxt_node);
                }
                neighbor = neighbor->next;
            }
        }
    }
public:
    Graph(int n, int _start, int _end) : node_count(n), start_node(_start), end_node(_end) {
        n = n + 1;
        list = new ListNode<T>*[n]();
        vis = new bool[n];
    };
    ~Graph() {}
    void add_edge(T u, T v);
    void erase_edge(T u, T v);
    int dfs_length(T s);
    void dfs_min(T s);
    int bfs_length(T t);
    void bfs_min(T t);
    int shortestPath(T s, T t);
    int connectCount(); // 连通分量个数
    void minimumNumber();
};

template <typename T>
void Graph<T>::add_edge(T u, T v) {
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = list[u];
    while (cur) {
        pre = cur;
        cur = cur->next;
    }
    if (!pre) list[u] = new ListNode<T>(v);
    else pre->next = new ListNode<T>(v);
    pre = nullptr;
    cur = list[v];
    while (cur) {
        pre = cur;
        cur = cur->next;
    }
    if (!pre) list[v] = new ListNode<T>(u);
    else pre->next = new ListNode<T>(u);
    edge_count++;
}

template <typename T>
void Graph<T>::erase_edge(T u, T v) {
    ListNode<T>* pre = nullptr;
    ListNode<T>* cur = list[u];
    while (cur && cur->val != v) {
        pre = cur;
        cur = cur->next;
    }
    if (!cur) {
        throw domain_error("这条边不存在！");
    }
    if (pre) {
        pre->next = cur->next;
        delete cur;
    } else {
        list[u] = cur->next;
        delete cur;
    }
    pre = nullptr;
    cur = list[v];
    while (cur && cur->val != u) {
        pre = cur;
        cur = cur->next;
    }
    if (!cur) {
        throw domain_error("这条边不存在！");
    }
    if (pre) {
        pre->next = cur->next;
        delete cur;
    } else {
        list[v] = cur->next;
        delete cur;
    }
    edge_count--;
}

template <typename T>
int Graph<T>::dfs_length(T s) {
    refresh();
    sort();
    dfs_clean(s);
    int res = 0;
    for (int i = 1; i <= node_count; i++) {
        res += (vis[i] ? 1 : 0);
    }
    return res;
}

template <typename T>
void Graph<T>::dfs_min(T s) {
    refresh();
    sort();
    dfs(s);
}

template <typename T>
int Graph<T>::bfs_length(T t) {
    refresh();
    sort();
    bfs_clean(t);
    int res = 0;
    for (int i = 1; i <= node_count; i++) {
        res += (vis[i] ? 1 : 0);
    }
    return res;
}

template <typename T>
void Graph<T>::bfs_min(T t) {
    refresh();
    sort();
    bfs(t);
}

template <typename T>
int Graph<T>::shortestPath(T s, T t) {
    // 怎么找最短路径？
    // 1. 如果不在同一个连通分量中
    // return -1;
    // 2. 如果在同一个连通分量中
    // 我是采用dfs还是bfs?
    // 单源最短路采用bfs
    refresh();
    sort();
    my_queue<T> q;
    q.push(s);
    vis[s] = true;
    int res = 0;
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            T node = move(q.front());
            q.pop();
            if (node == t) return res;
            ListNode<T>* neighbor = list[node];
            while (neighbor) {
                T nxt_node = neighbor->val;
                if (!vis[nxt_node]) {
                    q.push(nxt_node);
                    vis[nxt_node] = true;
                }
                neighbor = neighbor->next;
            }
        }
        res++;
    }
    return -1;
}

template <typename T>
int Graph<T>::connectCount() {
    refresh();
    sort();
    int res = 0;
    for (int u = 1; u <= node_count; u++) {
        if (!vis[u]) {
            dfs_clean(u);
            res++;
        }
    }
    return res;
}

template <typename T>
void Graph<T>::minimumNumber() {
    refresh();
    sort();
    int res = 0;
    for (int u = 1; u <= node_count; u++) {
        if (!vis[u]) {
            cout << u << " ";
            dfs_clean(u);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 0, m = 0, s = 0, t = 0;
    cin >> n >> m >> s >> t;
    Graph<int> graph(n, s, t);
    int id = 0, u = 0, v = 0;
    for (int i = 0; i < m; i++) {
        cin >> id >> u >> v;
        if (id == 0) {
            graph.add_edge(u, v);
        } else if (id == 1) {
            graph.erase_edge(u, v);
        }
    }
    // graph.output();
    // cout << "连通分量: " << graph.connectCount() << "\n";
    // cout << "每个连通分量的最小点 "; graph.minimumNumber(); cout << "\n";
    // cout << "dfs长度: " << graph.dfs_length(s) << "\n";
    // cout << "dfs序列: "; graph.dfs_min(s); cout << "\n";
    // cout << "bfs长度: " << graph.bfs_length(t) << "\n";
    // cout << "bfs序列: "; graph.bfs_min(t); cout << "\n";
    // cout << "最短路: " << graph.shortestPath(s, t) << "\n";
    cout << graph.connectCount() << "\n";
    graph.minimumNumber(); cout << "\n";
    cout << graph.dfs_length(s) << "\n";
    graph.dfs_min(s); cout << "\n";
    cout << graph.bfs_length(t) << "\n";
    graph.bfs_min(t); cout << "\n";
    cout << graph.shortestPath(s, t) << "\n";
    return 0;
}