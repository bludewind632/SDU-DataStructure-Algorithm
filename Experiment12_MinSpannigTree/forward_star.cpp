// 链式前向星
#include <iostream>
using namespace std;

struct Edge
{
    int to; // 这条边的终点
    int next; // 与这条边同起点的边的编号
    int w; // 边权
    Edge() = default;
    Edge(int _to, int _next = -1, int _w = 0) : to(_to), next(_next), w(_w) {}
};


int main() {
    int n = 0, e = 0;
    cin >> n >> e;
    Edge* edges = new Edge[e];
    int* head = new int[e];
    fill(head, head + e, -1);
    int u, v, w;
    for (int i = 0; i < e; i++) {
        cin >> u >> v >> w;
        edges[i].to = v;
        // 未遂
    }
    return 0;
}