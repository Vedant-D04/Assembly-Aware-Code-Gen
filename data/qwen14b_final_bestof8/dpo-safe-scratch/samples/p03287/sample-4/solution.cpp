#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n,m;
    cin >> n >> m;

    vector<ll> a(n);
    for(auto &x:a) cin >> x;

    vector<ll> pfs(n+1);
    for(int i=1;i<=n;i++){
        pfs[i] = (pfs[i-1] + a[i-1]) % m;
    }

    unordered_map<ll,ll> freq;
    freq[0] = 1;

    ll ans = 0;
    for(int i=1;i<=n;i++){
        if(freq.find(pfs[i]) != freq.end()){
            ans += freq[pfs[i]];
        }
        freq[pfs[i]]++;
    }

    cout << ans << '\n';
}
