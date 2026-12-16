#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    ll ans = R;

    if (N < 10) {
        ll diff = 10 - N;
        for (ll i = 0; i < diff; ++i) {
            ans += 100;
        }
    }
    cout << ans << '\n';
}
