#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    ll ans = R;

    if (N < 10) {
        ans += (10 - N) << 2; // Replace 100 * (10 - N) with (10 - N) << 2
    }
    cout << ans << '\n';
}
