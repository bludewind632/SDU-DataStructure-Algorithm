// Prim算法实现最小生成树
// 超时版本
#include <iostream>
#include "my_minHeap.h"
using namespace std;

struct myComp {
    bool operator() (int* a, int* b) {
        return a[2] > b[2]; // 返回true表示优先级: b > a
    }
    bool operator() (const int* a, const int* b) const {
        return a[2] > b[2]; // 返回true表示优先级: b > a
    }
};

long long mstPrim(int n, int e, int** edges) {
    bool* vis = new bool[n + 1] {};
    fill(vis + 1, vis + n + 1, false);
    minHeap<int*, myComp> hp;
    int start = 1;
    vis[start] = true;
    int remain_cnt = n - 1;
    for (int i = 0; i < e; i++) {
        if (edges[i][0] == start || edges[i][1] == start) {
            hp.push_heap(edges[i]);
        }
    }
    long long res = 0;
    while (remain_cnt > 0) {
        int* edge = move(hp.top());
        hp.pop_heap();
        int u = edge[0], v = edge[1], w = edge[2];
        if (vis[u] && vis[v]) continue;
        if (!vis[u]) {
            vis[u] = true;
            res += w;
            for (int i = 0; i < e; i++) {
                if (edges[i][0] == u || edges[i][1] == u) {
                    hp.push_heap(edges[i]);
                }
            }
        } else if (!vis[v]) {
            vis[v] = true;
            res += w;
            for (int i = 0; i < e; i++) {
                if (edges[i][0] == v || edges[i][1] == v) {
                    hp.push_heap(edges[i]);
                }
            }
        }
        remain_cnt--;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 0, e = 0;
    cin >> n >> e;
    int u = 0, v = 0, w = 0;
    int* data = new int[e * 3];
    int** edges = new int*[e];
    for (int i = 0; i < e; i++) {
        edges[i] = data + i * 3;
    }
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        edges[i][0] = u;
        edges[i][1] = v;
        edges[i][2] = w;
    }
    long long ans = mstPrim(n, e, edges);
    cout << ans << "\n";
    return 0;
}