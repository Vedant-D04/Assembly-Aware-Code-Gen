#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<ll> a(n), b(n), c(n);
    for(auto &x:a) cin >> x;
    for(auto &x:b) cin >> x;
    for(auto &x:c) cin >> x;
    
    sort(a.begin(),a.end());
    sort(b.begin(),b.end());
    sort(c.begin(),c.end());
    
    ll ans = 0;
    for(int i=0;i<n;i++){
        int ub = upper_bound(b.begin(),b.end(),a[i])-b.begin();
        int lb = lower_bound(c.begin(),c.end(),b[ub])-c.begin();
        ans += (ll)(n-ub)*(n-lb);
    }
    cout << ans;
}
