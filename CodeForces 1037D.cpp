#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    string s;
    vector<vector<int>>adj(n+1);
    vector<bool>visited(n+1,false);
    queue<int>q;
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int>order(n); //題目給的bfs順序
    for(int i=0;i<n;i++){
        cin >> order[i];
    }
    vector<int>pos(n+1); //pos[i] = i 在order中的位置
    for(int i=0;i<n;i++){
       pos[order[i]]=i; 
    } 
    for(int i=1;i<=n;i++){ //照order中位置排序每個節點的鄰居
        sort(adj[i].begin(),adj[i].end(),[&](int a, int b){
            return pos[a]<pos[b];
        });
    }
    vector<int>bfsOrder;
    q.push(1);
    visited[1]=true;
    
    while(!q.empty()){ //bfs
        int u=q.front();
        q.pop();
        bfsOrder.push_back(u);
        for(int v:adj[u]){
            if(!visited[v]){
                visited[v]=true;
                 q.push(v);
            }
        }
    }
    if(bfsOrder==order){ // 比較實際 BFS 與題目給的 order
        cout << "Yes" << endl;
    }else{
        cout << "No" << endl;       
    }
    return 0;
}