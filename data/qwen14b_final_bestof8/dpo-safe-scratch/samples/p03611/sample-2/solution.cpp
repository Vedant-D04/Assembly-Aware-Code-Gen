#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    
    map<int,int> freq;
    for(auto &x : a){
        freq[x]++;
        if(x-1 >= 0) freq[x-1]++;
        if(x+1 < 100000) freq[x+1]++;
    }
    
    int ans = 0;
    for(auto &[key,value] : freq){
        ans = max(ans,value);
    }
    
    cout << ans;
}
