// Prim算法实现最小生成树
// RE且WA版本
#include <iostream>
#include "my_minHeap.h"
using namespace std;

struct edge
{
    int u, v, w;
};
struct edge_cmp
{
    bool operator() (const edge& a, const edge& b) const {
        return a.w > b.w;
    }
};

long long mstPrim(int n, int e, int** g) {
    bool* vis = new bool[n + 1] {};
    fill(vis + 1, vis + n + 1, false);
    minHeap<edge, edge_cmp> hp;
    int start = 1;
    vis[start] = true;
    int remain_cnt = n - 1;
    for (int y = 1; y <= n; y++) {
        if (g[start][y] != -1) {
            hp.push_heap({start, y, g[start][y]});
        }
    }
    long long res = 0;
    // while (!hp.empty()) {
    //     edge ele = move(hp.top());
    //     hp.pop_heap();
    //     cout << ele.u << " " << ele.v << " " << ele.w << endl;
    // }
    while (remain_cnt > 0) {
        edge ele = move(hp.top());
        hp.pop_heap();
        int u = ele.u, v = ele.v, w = ele.w;
        if (vis[u] && vis[v]) continue;
        if (!vis[u]) {
            vis[u] = true;
            res += w;
            for (int y = 1; y <= n; y++) {
                if (g[u][y] != -1) {
                    hp.push_heap({u, y, g[u][y]});
                }
            }
        } else if (!vis[v]) {
            vis[v] = true;
            res += w;
            for (int y = 1; y <= n; y++) {
                if (g[v][y] != -1) {
                    hp.push_heap({v, y, g[v][y]});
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
    int* data = new int[(n + 1) * (n + 1)];
    fill(data, data + (n + 1) * (n + 1), -1);
    int** g = new int*[n + 1];
    for (int i = 0; i <= n; i++) {
        g[i] = data + i * (n + 1);
    }
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        g[u][v] = w;
        g[v][u] = w;
    }
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) {
    //         cout << g[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    long long ans = mstPrim(n, e, g);
    cout << ans << "\n";
    return 0;
}