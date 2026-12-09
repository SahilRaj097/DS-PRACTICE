// Airline Route and Flight Management System
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int N = 5;
vector<pair<int,int>> flights[N];
struct Edge { int u,v,w; };

void bfs(int s) {
    bool visited[N]={}; queue<int> q; q.push(s); visited[s]=true;
    cout << "Connected airports (BFS): ";
    while(!q.empty()) {
        int u=q.front(); q.pop(); cout<<u<<" ";
        for(auto x:flights[u]) if(!visited[x.first]) visited[x.first]=true,q.push(x.first);
    }
    cout<<endl;
}
void dfs(int u,bool visited[]) {
    visited[u]=true; cout<<u<<" ";
    for(auto x:flights[u]) if(!visited[x.first]) dfs(x.first,visited);
}
int main() {
    vector<Edge> edges={{0,1,100},{0,2,250},{1,2,80},{1,3,200},{2,3,100},{2,4,300},{3,4,90}};
    for(auto e:edges) flights[e.u].push_back({e.v,e.w}),flights[e.v].push_back({e.u,e.w});

    bfs(0);
    bool visited[N]={}; cout<<"DFS: "; dfs(0,visited); cout<<endl;

    vector<int> d(N,INT_MAX); d[0]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({0,0});
    while(!pq.empty()) {
        auto [cost,u]=pq.top(); pq.pop();
        if(cost!=d[u]) continue;
        for(auto x:flights[u]) if(d[x.first]>cost+x.second)
            d[x.first]=cost+x.second,pq.push({d[x.first],x.first});
    }
    cout<<"Cheapest route cost from airport 0: ";
    for(int x:d) cout<<(x==INT_MAX?-1:x)<<" ";
    cout<<endl;

    sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.w<b.w;});
    int p[N]; for(int i=0;i<N;i++) p[i]=i;
    int total=0;
    cout<<"Minimum-cost flight network (Kruskal):\n";
    for(auto e:edges) {
        int a=e.u,b=e.v; while(p[a]!=a)a=p[a]; while(p[b]!=b)b=p[b];
        if(a!=b) {p[a]=b;total+=e.w;cout<<e.u<<" - "<<e.v<<" : "<<e.w<<endl;}
    }
    cout<<"Minimum network cost = "<<total<<endl;
    return 0;
}
