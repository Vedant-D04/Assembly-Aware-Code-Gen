#include <iostream>
#include <cstdio>

using namespace std;

typedef long long ll;

ll rev(ll n) {
    ll res = 0;
    while (n > 0) {
        res = res * 10 + n % 10;
        n /= 10;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll D;
    cin >> D;

    ll count = 0;
    for (ll i = 1; ; ++i) {
        if (rev(i) == i + D) {
            ++count;
        }
        if (i > 1e18 / 10 - D) break; // To prevent overflow
    }

    cout << count << '\n';
    return 0;
}
