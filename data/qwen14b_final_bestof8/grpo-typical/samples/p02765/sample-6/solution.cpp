#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    ll ans = R + (N < 10 ? 100 * (10 - N) : 0);
    cout << ans << '\n';
}
