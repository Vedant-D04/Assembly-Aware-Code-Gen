#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<ll> a(n), b(n), c(n);
    for(int i = 0; i < n; i++) cin >> a[i];
    for(int i = 0; i < n; i++) cin >> b[i];
    for(int i = 0; i < n; i++) cin >> c[i];

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());

    ll ans = 0;
    for(int i = 0; i < n; i++){
        int bi = lower_bound(b.begin(), b.end(), a[i] + 1) - b.begin();
        int ci = lower_bound(c.begin(), c.end(), b[bi] + 1) - c.begin();
        if(bi >= n || ci >= n) continue;
        ans += (ll)(n - ci);
    }

    cout << ans << '\n';
}
