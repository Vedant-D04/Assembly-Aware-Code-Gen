#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    map<int,int> freq;
    for(auto &x:a){
        freq[x+1]++;
        freq[x-1]++;
        freq[x]++;
    }
    int ans = 0;
    for(auto &[k,v]:freq){
        ans = max(ans,v);
    }
    cout << ans;
}
