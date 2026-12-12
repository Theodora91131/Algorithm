#include<bits/stdc++.h>
using namespace std;
struct Edge{
    int to;
    int weight;
};
const long long INF = LLONG_MAX;
vector<int> blocked[100005]; // Blocked nodes for each node
vector<Edge> adj[100005]; // Adjacency list representation of the graph
vector<long long> dist(100005, INF); // Distance array initialized to INF
vector<int> parent(100005, -1); // Parent array to reconstruct the path
void init(){
    fill(dist.begin(), dist.end(), INF);
    fill(parent.begin(), parent.end(), -1);
    dist[1] = 0; // Assuming source is node 1
}
bool relax(int u, int v, int w, long long departure){
    if(dist[v] > departure + w){
        dist[v] = departure + w;
        parent[v] = u;
        return true;
    }
    return false;
}

long long getDepartureTime(int u, long long t){
    auto it = lower_bound(blocked[u].begin(), blocked[u].end(), t);
    while(it != blocked[u].end() && *it == t){
        t++;
        it++;
    }
    return t;
}

void dijkstra(vector<Edge> adj[], int n, int start){
    init();
    dist[start] = 0;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;// Min-heap priority queue
    pq.push({0, start});
    
    while(!pq.empty()){
        auto [d, u] = pq.top(); //d	從 priority_queue 取出的距離紀錄 
        pq.pop();
        
        if(d != dist[u]) continue; // Skip if not the shortest distance
        
        long long departure = getDepartureTime(u, d); // Get the departure time considering blocked nodes
        for(auto edge : adj[u]){
            int v = edge.to;
            int w = edge.weight;
            if(relax(u, v, w, departure)){
                pq.push({dist[v], v});
            }
        }
    }
}
int main(){
    int n, m;
    cin >> n >> m;
    for(int i=1; i<=m; i++){ // Read edges
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    
    for(int i=1; i<=n; i++){ // Read blocked nodes
        int k;
        cin >> k;
        for(int j=0; j<k; j++){
            int t;
            cin >> t;
            blocked[i].push_back(t);
        }
    }
    dijkstra(adj, n, 1);
    cout << (dist[n] == INF ? -1 : dist[n]) << endl; // Output the shortest distance to node n
    
    return 0;
}