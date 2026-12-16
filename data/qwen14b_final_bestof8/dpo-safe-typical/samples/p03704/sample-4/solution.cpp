#include <bits/stdc++.h>
using namespace std;

long long func(long long x) {
    return x % 10;
}

long long work(long long delta, int i, bool zero_allowed) {
    if (i == 0) return delta == 0;
    if (delta < 0 || delta >= 10 * i) return 0;
    long long ans = 0;
    for (int d = (zero_allowed ? 0 : 1); d <= 9; ++d) {
        if (func(d) + d > delta) break;
        if (delta == func(d) + d) {
            if (i == 1) ans += 1;
        } else {
            ans += work(delta - func(d) - d, i - 1, true);
        }
    }
    return ans;
}

int main() {
    long long delta;
    cin >> delta;
    long long ans = 0;
    for (int i = 1; i <= 18; ++i) {
        ans += work(delta, i, false);
    }
    cout << ans << '\n';
    return 0;
}
