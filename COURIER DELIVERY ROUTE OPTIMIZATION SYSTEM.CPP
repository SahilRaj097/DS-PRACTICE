// Courier Delivery Route Optimization System
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int N=5;
vector<pair<int,int>> roads[N];
struct Edge { int u,v,w; };

int main() {
    // 0 = Warehouse; 1..4 = delivery centers
    vector<Edge> edges={{0,1,4},{0,2,2},{1,2,1},{1,3,5},{2,3,8},{2,4,10},{3,4,2}};
    for(auto e:edges) roads[e.u].push_back({e.v,e.w}),roads[e.v].push_back({e.u,e.w});

    bool visited[N]={}; queue<int> q; q.push(0); visited[0]=true;
    cout<<"Reachable delivery locations (BFS): ";
    while(!q.empty()) {
        int u=q.front();q.pop();cout<<u<<" ";
        for(auto x:roads[u]) if(!visited[x.first]) visited[x.first]=true,q.push(x.first);
    }
    cout<<endl;

    vector<int> dist(N,INT_MAX),parent(N,-1); dist[0]=0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({0,0});
    while(!pq.empty()) {
        auto [cost,u]=pq.top();pq.pop();
        if(cost!=dist[u]) continue;
        for(auto x:roads[u]) if(dist[x.first]>cost+x.second) {
            dist[x.first]=cost+x.second;parent[x.first]=u;pq.push({dist[x.first],x.first});
        }
    }
    int destination=4;
    cout<<"Shortest delivery distance to location "<<destination<<" = "<<dist[destination]<<endl;
    cout<<"Route: ";
    vector<int> path;
    for(int v=destination;v!=-1;v=parent[v]) path.push_back(v);
    reverse(path.begin(),path.end());
    for(int v:path) cout<<v<<" ";
    cout<<endl;

    sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.w<b.w;});
    int p[N];for(int i=0;i<N;i++)p[i]=i;
    int total=0;
    cout<<"Minimum-cost transportation network:\n";
    for(auto e:edges) {
        int a=e.u,b=e.v;while(p[a]!=a)a=p[a];while(p[b]!=b)b=p[b];
        if(a!=b){p[a]=b;total+=e.w;cout<<e.u<<" - "<<e.v<<" : "<<e.w<<endl;}
    }
    cout<<"Total network cost = "<<total<<endl;
    return 0;
}
