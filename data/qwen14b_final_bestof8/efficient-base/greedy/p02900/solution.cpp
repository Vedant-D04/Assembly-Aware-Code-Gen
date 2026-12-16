#include <iostream>
#include <cmath>

using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;

    ll g = gcd(A, B);
    int ans = 0;

    for (ll i = 1; i <= sqrt(g); ++i) {
        if (g % i == 0) {
            ++ans;
            if (i != g / i) {
                ++ans;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}
