#include<bits/stdc++.h>
using namespace std;
int farest = 0, maxDist = 0;
void DFS(int u,int dis,vector<pair<int,int>> adj[],vector<bool>&vis){
    vis[u] = true;
    
    for(const auto& edge:adj[u]){
        int v = edge.first;
        int w = edge.second;
        if(!vis[v]){
            if(dis+w > maxDist){
                maxDist = dis+w;
                farest = v;
            }
            DFS(v,dis+w,adj,vis);
        }
    }
}
int main(){
    string line;
    int start = -1;
    vector<bool>vis(10005,false);
    vector<pair<int,int>>adj[10005];
    while(getline(cin,line)){
        if(!line.empty()){
            stringstream ss(line);
            int u,v,w;
            ss >> u >> v >> w;
            adj[u].push_back({v,w});
            adj[v].push_back({u,w});
            if(start == -1){
                start = u;
            }
        }else{
            DFS(start,0,adj,vis);//找到最遠的點
            fill(vis.begin(),vis.end(),false);
            maxDist = 0;
            start = -1;
            DFS(farest,0,adj,vis);//從最遠的點出發，
            cout << maxDist << endl;
            for(int i = 0; i < 10005; i++){
                adj[i].clear();
            }
            fill(vis.begin(),vis.end(),false);
            farest = 0;
            maxDist = 0;
            start = -1;
        }
    }
    if(start != -1){
        DFS(start,0,adj,vis);//找到最遠的點
        fill(vis.begin(),vis.end(),false);
        maxDist = 0;
        start = -1;
        DFS(farest,0,adj,vis);//從最遠的點出發，
        cout << maxDist << endl;
    }
    return 0;
}