#include<iostream>
#include<vector>
#include<algorithm>
#include<utility>
#include<cmath>
#include<iomanip>

using namespace std;

bool cmp(pair<int,int>a,pair<int,int>b){
    if(a.first==b.first){
        return a.second<b.second;
    }
    return a.first<b.first;
}
int main(){
    int n;
    cin >> n;
    vector<pair<int,int>>v(n);
    for(int i=0;i<n;i++){
        int a,b;
        cin >> a >> b;
        v[i] = {a,b};
    }
    sort(v.begin(),v.end(),cmp);
    int current_first = v[0].first;
    int current_second = v[0].second;
    int len = v[0].second - v[0].first;
    for(int i=1;i<n;i++){
        if(v[i].first<=current_second){
            current_second = max(current_second,v[i].second);
        }else{
            cout << current_first << " " << current_second << endl;
            current_first = v[i].first;
            current_second = v[i].second;
        }
    }
    cout << current_first << " " << current_second << endl;
    return 0;
}