#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll n, k;
    cin >> n >> k;
    
    vector<ll> a(n);
    for(auto &x: a) cin >> x;
    
    vector<ll> prefix_sum(n + 1, 0);
    for(int i = 0; i < n; ++i){
        prefix_sum[i + 1] = (prefix_sum[i] + a[i]) % k;
    }
    
    unordered_map<ll, ll> freq;
    ll ans = 0;
    for(int i = 0; i <= n; ++i){
        ll target = (prefix_sum[i] + i) % k;
        if(freq.count(target)){
            ans += freq[target];
        }
        freq[target]++;
    }
    
    cout << ans;
}
