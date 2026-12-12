#include<bits/stdc++.h>
using namespace std;
bool isColored=false;
void DFS(int u, vector<vector<int>>& adj, vector<int>& color){
    for(int v : adj[u]){
        if(color[v] == -1){
            color[v] = 1-color[u]; //u = 0 → v = 1 - 0 = 1 ; u = 1 → v = 1 - 1 = 0
            DFS(v, adj, color);
        }else if(color[v] == color[u]){
            isColored = true;
            return;
        }
    }
}

int main(){

    int n, l;
    while(cin >> n && n !=0){
        cin >> l;
        isColored = false;
        vector<int> color(n, -1);
        vector<vector<int>> adj(n); 
        for(int i = 0; i<l ;i++){
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        color[0] = 0;
        DFS(0, adj,color);
        if(isColored){
            cout << "NOT BICOLORABLE." << endl;
        }else{
            cout << "BICOLORABLE." << endl;
        }
    }    
    return 0;
} 