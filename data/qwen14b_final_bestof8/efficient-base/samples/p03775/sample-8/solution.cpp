#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll num_digits(ll n) {
    return n > 0 ? (ll)log10(n) + 1 : 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N;
    cin >> N;

    ll min_digits = LLONG_MAX;

    for (ll i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            ll A = i;
            ll B = N / i;
            ll digits = max(num_digits(A), num_digits(B));
            if (digits < min_digits) {
                min_digits = digits;
            }
        }
    }

    cout << min_digits << '\n';

    return 0;
}
