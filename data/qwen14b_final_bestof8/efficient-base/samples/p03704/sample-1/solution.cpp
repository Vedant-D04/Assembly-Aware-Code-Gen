#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll rev(ll n) {
    ll rn = 0;
    while (n > 0) {
        rn = rn * 10 + n % 10;
        n /= 10;
    }
    return rn;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll D;
    cin >> D;
    
    ll count = 0;
    for (ll N = 1; ; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
        // Stop early if N becomes too large
        if (N > 1e9 - D) break;
    }
    
    cout << count << '\n';
    return 0;
}
