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
    for (ll N = 1; N <= 1e9 - D; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
