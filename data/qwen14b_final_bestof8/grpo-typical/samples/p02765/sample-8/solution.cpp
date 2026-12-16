#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    ll penalty = 100 * max(0LL, 10 - N);
    ll ans = R + penalty;

    cout << ans << '\n';
}
