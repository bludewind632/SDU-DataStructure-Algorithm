#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T, typename Comp>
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
    Comp comp;
public:
    minHeap(int capacity = 50) : heapCapacity(capacity), heapSize(0) {
        heap = new T[heapCapacity];
    }
    ~minHeap() { delete[] heap;}
    void push_heap(T val);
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

template <typename T, typename Comp>
void minHeap<T, Comp>::push_heap(T val) {
    if (heapSize == heapCapacity - 1) resize();
    int cur_idx = ++heapSize;
    while (cur_idx != 1 && comp(heap[cur_idx / 2], val)) {
        heap[cur_idx] = heap[cur_idx / 2];
        cur_idx /= 2;
    }
    heap[cur_idx] = val;
}
template <typename T, typename Comp>
void minHeap<T, Comp>::pop_heap() {
    if (heapSize == 0) {
        throw domain_error("堆内没有元素！");
    }
    T val = move(heap[heapSize--]);
    int cur_idx = 1, child_idx = 2;
    while (child_idx <= heapSize) {
        if (child_idx < heapSize && comp(heap[child_idx], heap[child_idx + 1])) {
            child_idx++;
        }
        if (!comp(val, heap[child_idx])) {
            break;
        }
        heap[cur_idx] = heap[child_idx];
        cur_idx = child_idx;
        child_idx *= 2;
    }
    heap[cur_idx] = val;
}

struct Edge
{
    int to, w;
    Edge() = default;
    Edge(int _to, int _w) : to(_to), w(_w) {}
};
struct EdgeComp
{
    bool operator() (const Edge& a, const Edge& b) const {
        return a.w > b.w; // return true表示优先级: b > a
    }
};
struct EdgeNode {
    Edge edge;
    EdgeNode* next;
    EdgeNode(Edge _edge, EdgeNode* _next = nullptr) : edge(_edge), next(_next) {}
};

long long mstPrim(int n, EdgeNode** list) {
    bool* vis = new bool[n + 1] {};
    fill(vis, vis + n + 1, false);
    minHeap<Edge, EdgeComp> hp;
    int start = 1;
    vis[start] = true;
    EdgeNode* cur = list[start];
    while (cur) {
        hp.push_heap(cur->edge);
        cur = cur->next;
    }
    int remain_cnt = n - 1;
    long long res = 0;
    while (remain_cnt > 0) {
        Edge edge = move(hp.top());
        hp.pop_heap();
        if (vis[edge.to]) {
            continue;
        }
        res += edge.w;
        EdgeNode* cur = list[edge.to];
        while (cur) {
            // 有一个问题
            // 有的边会重复入堆
            // 但是并不影响结果的正确性
            hp.push_heap(cur->edge);
            cur = cur->next;
        }
        vis[edge.to] = true;
        remain_cnt--;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 0, e = 0;
    cin >> n >> e; // n个顶点(1, 2, ..., n), e条边
    int u = 0, v = 0, w = 0;
    EdgeNode** list = new EdgeNode*[n + 1]();
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        // Edge edge1(v, w);
        // Edge edge2(u, w);
        // EdgeNode* pre = nullptr;
        // EdgeNode* cur = list[u];
        // while (cur) {
        //     pre = cur;
        //     cur = cur->next;
        // }
        // if (!pre) list[u] = new EdgeNode(edge1);
        // else pre->next = new EdgeNode(edge1);
        // pre = nullptr;
        // cur = list[v];
        // while (cur) {
        //     pre = cur;
        //     cur = cur->next;
        // }
        // if (!pre) list[v] = new EdgeNode(edge2);
        // else pre->next = new EdgeNode(edge2);
        // 尾插太慢了, 改成头插
        list[u] = new EdgeNode(Edge(v, w), list[u]);
        list[v] = new EdgeNode(Edge(u, w), list[v]);
    }

    long long ans = mstPrim(n, list);
    cout << ans << "\n";
    return 0;
}