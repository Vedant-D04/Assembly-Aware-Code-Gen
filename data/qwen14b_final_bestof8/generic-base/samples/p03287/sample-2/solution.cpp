#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll n, m;
    cin >> n >> m;
    vector<ll> a(n);
    for(auto &x: a) cin >> x;
    vector<ll> prefix_sum(n+1, 0);
    for(int i=0; i<n; ++i){
        prefix_sum[i+1] = (prefix_sum[i] + a[i]) % m;
    }
    map<ll, ll> count;
    ll ans = 0;
    for(auto &x: prefix_sum){
        if(count.find(x) != count.end()){
            ans += count[x];
        }
        count[x]++;
    }
    cout << ans << '\n';
    return 0;
}
