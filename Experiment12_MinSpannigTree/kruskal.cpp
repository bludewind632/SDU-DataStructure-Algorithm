// Kruskal算法实现最小生成树
#include <iostream>
#include <numeric>
using namespace std;

// 并查集
template <typename T>
class UF
{
private:
    T* fa;
    T* rank;
    int cc = 0;
public:
    UF(int n) : cc(n) {
        n = n + 1;
        fa = new T[n] {};
        iota(fa, fa + n, 0);
        rank = new T[n] {};
        fill(rank, rank + n, 1);
    }
    T find(T x) {
        if (fa[x] != x) {
            fa[x] = find(fa[x]);
        }
        return fa[x];
    }
    bool merge(T x, T y) {
        T root_x = find(x), root_y = find(y);
        if (root_x == root_y) {
            return false;
        }
        if (rank[root_x] > rank[root_y]) {
            fa[root_y] = root_x;
        } else {
            fa[root_x] = root_y;
            if (rank[root_x] == rank[root_y]) {
                rank[root_y]++;
            }
        }
        cc--;
        return true;
    }
    int count() { return cc; }
};

// 挖坑法快速排序
int partition(int** edges, int* w, int l, int r) {
    int pivot = w[l];
    int e0 = edges[l][0], e1 = edges[l][1], e2 = edges[l][2];
    while (l < r) {
        while (l < r && w[r] >= pivot) r--;
        w[l] = w[r]; edges[l][0] = edges[r][0];
        edges[l][1] = edges[r][1]; edges[l][2] = edges[r][2];
        while (l < r && w[l] < pivot) l++;
        w[r] = w[l]; edges[r][0] = edges[l][0];
        edges[r][1] = edges[l][1]; edges[r][2] = edges[l][2];
    }
    w[l] = pivot;
    edges[l][0] = e0; edges[l][1] = e1; edges[l][2] = e2;
    return l;
}
void QuickSort(int** edges, int* w, int l, int r) {
    if (l >= r) return;
    int mid = partition(edges, w, l, r);
    QuickSort(edges, w, l, mid - 1);
    QuickSort(edges, w, mid + 1, r);
}

// Kruskal最小生成树
long long mstKruskal(int n, int e, int** edges) {
    int* w = new int[e] {};
    for (int i = 0; i < e; i++) {
        w[i] = edges[i][2];
    }
    // cout << "排序前: " << "\n";
    // for (int i = 0; i < e; i++) {
    //     cout << edges[i][0] << " " << edges[i][1] << " " << edges[i][2] << "\n";
    // }
    // 将边按照权重大小进行排序
    QuickSort(edges, w, 0, e - 1);
    UF<int> uf(n);
    long long res = 0;
    // cout << "排序后: " << "\n";
    // for (int i = 0; i < e; i++) {
    //     cout << edges[i][0] << " " << edges[i][1] << " " << edges[i][2] << "\n";
    // }
    for (int i = 0; i < e; i++) {
        if (uf.merge(edges[i][0], edges[i][1])) {
            res += edges[i][2];
            if (uf.count() == 1) break;
        }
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
    long long ans = mstKruskal(n, e, edges);
    cout << ans << "\n";
    return 0;
}

// int数据范围溢出, 改用long long