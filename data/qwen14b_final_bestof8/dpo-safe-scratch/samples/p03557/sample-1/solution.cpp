#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<ll> a(n), b(n), c(n);
    for(int i=0;i<n;i++) cin >> a[i];
    for(int i=0;i<n;i++) cin >> b[i];
    for(int i=0;i<n;i++) cin >> c[i];

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());

    ll ans = 0;
    for(int i=0;i<n;i++){
        int p = lower_bound(a.begin(), a.end(), b[i]+1) - a.begin();
        int q = upper_bound(c.begin(), c.end(), b[i]) - c.begin();
        ans += (ll)p * (n-q);
    }

    cout << ans << "\n";

    return 0;
}
