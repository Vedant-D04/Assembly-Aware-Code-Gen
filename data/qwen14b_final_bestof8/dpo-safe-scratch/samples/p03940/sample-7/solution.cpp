#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll e,t;
    cin >> n >> e >> t;
    vector<ll> xs(n);
    for(auto &x:xs) cin >> x;
    ll ans = 0;
    for(int i=0;i<n;++i){
        if(i+1 < n){
            ll d = xs[i+1] - xs[i];
            ans += max(d-t,0ll);
        }
    }
    ans += max(e - xs.back() - t,0ll);
    ans += e;
    cout << ans;
}
