#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<int> a(n);
    for(int &x:a) cin >> x;
    
    map<int,int> freq;
    for(int x:a){
        freq[x]++;
        if(x>0) freq[x-1]++;
        if(x<100000) freq[x+1]++;
    }
    
    int ans = 0;
    for(auto [k,v]:freq) ans = max(ans,v);
    cout << ans;
}
