#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m,q;
    cin >> n >> m >> q;
    vector<int> a(q);
    for(auto &x:a) cin >> x;
    map<int,int> mp;
    for(auto x:a) mp[x]++;
    for(auto [x,y]:mp){
        if(y > n){
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n";
}
