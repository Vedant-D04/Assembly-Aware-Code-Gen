#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    // Calculate the adjustment factor directly
    ll adjustment = max(0LL, 10 - N) * 100;

    ll ans = R + adjustment;
    cout << ans << '\n';
}
