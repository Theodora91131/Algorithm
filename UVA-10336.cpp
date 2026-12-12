#include<bits/stdc++.h>
using namespace std;
int f[400005],sz[400005];

void init(int n){
    for(int i =0; i <= n; i++){
        f[i] = i;
        sz[i] = 1;
    }
}
int find(int x){
    if(f[x] == x) return x;
    return f[x]=find(f[x]);
}
void merge(int x, int y){
    x = find(x), y = find(y);
    if(x == y) return;
    if(sz[x] < sz[y]) swap(x,y);
    sz[x] += sz[y];
    f[y] = x;
}
int main(){
    int n;
    cin >> n;
    for(int tc = 1; tc <= n; tc++){
        int a, b;
        cin >> a >> b;
        vector<string> arr(a);
        for(int i = 0; i < a; i++){
            cin >> arr[i];
        }
        int cnt[26]={};
        init(a * b);
        for(int i = 0; i < a; i++){ // Step 1: 合併相同字母的相鄰格子
            for(int j = 0; j < b; j++){
                if(i > 0 && arr[i][j] ==arr[i-1][j] ){
                    merge(i*b+j, (i-1)*b+j);
                    cnt[arr[i][j]]++;
                }
                if(j > 0 && arr[i][j] ==arr[i][j-1]){
                    merge(i*b+j, i*b+j-1);
                    cnt[arr[i][j]]++;
                }
                
            }
        }
         // Step 2: 統計每個字母的連通區塊數量
        for(int i = 0; i < a; i++){
            for(int j = 0; j < b; j++){
                int u = i*b+j;

                if(find(u) == u){
                    cnt[arr[i][j]-'a']++;
                }
            }
        }
         vector<pair<char,int>> ans;  // Step 3: 建立排序用的 vector
         for(int i = 0; i < 26; i++){
            if(cnt[i] > 0){
                ans.push_back({'a'+i, cnt[i]});
            }
        }
        sort(ans.begin(), ans.end(), [](const pair<char,int>& a, const pair<char,int>& b){
            if(a.second != b.second) return a.second > b.second; // 按照連通區塊數量降序排序
            return a.first < b.first; // 如果連通區塊數量相同，按字母升序排序
        });
        cout << "World #" << tc << "\n";

        for(auto [c, count] : ans)
            cout << c << ": " << count << "\n";
    }
    return 0;

}