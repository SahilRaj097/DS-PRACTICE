// Smart City Road Navigation and Connectivity System
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int N = 5;
vector<pair<int,int>> g[N];
struct Edge { int u, v, w; };

void bfs(int start) {
    bool seen[N] = {};
    queue<int> q; q.push(start); seen[start] = true;
    cout << "BFS: ";
    while (!q.empty()) {
        int u = q.front(); q.pop(); cout << u << " ";
        for (auto e : g[u]) if (!seen[e.first]) seen[e.first] = true, q.push(e.first);
    }
    cout << endl;
}
void dfsVisit(int u, bool seen[]) {
    seen[u] = true; cout << u << " ";
    for (auto e : g[u]) if (!seen[e.first]) dfsVisit(e.first, seen);
}
void dijkstra(int s) {
    vector<int> d(N, INT_MAX); d[s] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0,s});
    while (!pq.empty()) {
        auto [cost,u] = pq.top(); pq.pop();
        if (cost != d[u]) continue;
        for (auto e : g[u]) if (d[e.first] > cost + e.second) {
            d[e.first] = cost + e.second; pq.push({d[e.first], e.first});
        }
    }
    cout << "Shortest distances from " << s << ": ";
    for (int x : d) cout << (x == INT_MAX ? -1 : x) << " ";
    cout << endl;
}
int main() {
    vector<Edge> edges = {{0,1,4},{0,2,2},{1,2,1},{1,3,5},{2,3,8},{2,4,10},{3,4,2}};
    for (auto e : edges) g[e.u].push_back({e.v,e.w}), g[e.v].push_back({e.u,e.w});

    bfs(0);
    bool seen[N] = {};
    cout << "DFS: "; dfsVisit(0, seen); cout << endl;
    dijkstra(0);

    sort(edges.begin(), edges.end(), [](Edge a, Edge b){ return a.w < b.w; });
    int parent[N]; for (int i=0;i<N;i++) parent[i]=i;
    auto findRoot = [&](int x) { while(parent[x]!=x) x=parent[x]; return x; };
    int total=0;
    cout << "MST edges (Kruskal):\n";
    for (auto e : edges) {
        int a=findRoot(e.u), b=findRoot(e.v);
        if(a!=b) { parent[a]=b; total+=e.w; cout<<e.u<<" - "<<e.v<<" : "<<e.w<<endl; }
    }
    cout << "Minimum network cost = " << total << endl;
    return 0;
}
