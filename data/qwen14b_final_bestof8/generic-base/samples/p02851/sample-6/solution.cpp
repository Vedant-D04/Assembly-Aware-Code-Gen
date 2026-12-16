#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll k;
    cin >> n >> k;
    vector<ll> a(n);
    for(auto &x:a) cin >> x;

    vector<ll> prefix_sum(n+1,0);
    for(int i=0;i<n;i++){
        prefix_sum[i+1] = (prefix_sum[i] + a[i]) % k;
    }

    map<ll, ll> freq;
    ll ans = 0;
    for(int i=0;i<=n;i++){
        ll target = (prefix_sum[i] + i) % k;
        if(freq.find(target) != freq.end()){
            ans += freq[target];
        }
        freq[prefix_sum[i]]++;
    }

    cout << ans << "\n";
}
