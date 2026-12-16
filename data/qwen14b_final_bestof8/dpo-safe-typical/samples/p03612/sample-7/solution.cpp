#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll n;
    cin >> n;

    vector<ll> a(n);
    for (ll i = 0; i < n; ++i) {
        cin >> a[i];
    }

    ll ans = 0;
    for (ll i = 0; i < n; ++i) {
        if (a[i] == i + 1) {
            if (i == n - 1) {
                swap(a[i], a[i - 1]);
            } else {
                swap(a[i], a[i + 1]);
            }
            ans++;
        }
    }

    cout << ans;
    return 0;
}
