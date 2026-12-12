
#include<bits/stdc++.h>

using namespace std;
int main(){
int L, R, C;
    while(cin >> L >> R >> C && (L || R || C)){
        vector<vector<vector<char>>> arr(L, vector<vector<char>>(R, vector<char>(C)));
        vector<vector<vector<int>>> dist(L, vector<vector<int>>(R, vector<int>(C, -1)));
        vector<vector<vector<bool>>> vis(L, vector<vector<bool>>(R,vector<bool>(C,false)));
        vector<vector<int>> dir = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
        queue<tuple<int,int,int>> q;
        int ez, ex, ey;
        for(int i =0; i<L; i++){
            for(int j=0; j<R; j++){
                for(int k=0; k<C; k++){
                    cin >> arr[i][j][k];
                    if(arr[i][j][k] == 'S'){
                        dist[i][j][k]=0;
                        vis[i][j][k] = true;
                        q.push({i,j,k});
                    }
                    if(arr[i][j][k] == 'E'){
                        ez = i;
                        ex = j;
                        ey = k;
                    }
                }
            }
        }
       
        while(!q.empty()){
            auto [z,x,y] = q.front();
            q.pop();
            for(auto d: dir){
                int nz = z + d[0];
                int nx = x + d[1];
                int ny = y + d[2];
                if(nz >= 0 && nz < L && nx >= 0 && nx < R && ny >= 0 && ny < C){
                    if(arr[nz][nx][ny] != '#' && !vis[nz][nx][ny]){
                        vis[nz][nx][ny] = true;
                        dist[nz][nx][ny] = dist [z][x][y] + 1;
                        q.push({nz,nx, ny});
                    }
                    
                } 
            } 
        }
        if(dist[ez][ex][ey] == -1 ){
            cout << "Trapped!" << endl;
        }else{
            cout << "Escaped in " << dist[ez][ex][ey] << " minute(s)." << endl;
        }
    }
    return 0;
}