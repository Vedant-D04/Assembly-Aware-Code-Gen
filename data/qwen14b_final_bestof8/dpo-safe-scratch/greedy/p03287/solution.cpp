#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll m;
    cin >> n >> m;
    vector<ll> a(n);
    for(auto &x:a) cin >> x;
    
    vector<ll> prefix(n+1,0);
    for(int i=0;i<n;i++){
        prefix[i+1] = (prefix[i]+a[i])%m;
    }
    
    map<ll,ll> mp;
    ll ans = 0;
    for(int i=0;i<=n;i++){
        if(mp.count(prefix[i])){
            ans += mp[prefix[i]];
        }
        mp[prefix[i]]++;
    }
    
    cout << ans;
}
