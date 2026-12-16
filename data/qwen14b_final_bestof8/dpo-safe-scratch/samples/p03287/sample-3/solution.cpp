#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll m;
    cin >> n >> m;
    
    vector<ll> a(n+1);
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
        
    for(int i = 1; i <= n; ++i)
        a[i] += a[i-1];
        
    map<ll, ll> mp;
    mp[0] = 1;
    ll ans = 0;
    for(int i = 1; i <= n; ++i){
        ll val = (a[i] % m + m) % m;
        if(mp.count(val)){
            ans += mp[val];
        }
        mp[val]++;
    }
    
    cout << ans;
}
