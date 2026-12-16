#include <iostream>
#include <algorithm>
#include <immintrin.h>

using namespace std;

typedef long long ll;

inline ll min(ll a, ll b) {
    return a < b ? a : b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L, n;
    cin >> L >> n;

    ll A[200005], S[200005] = {0};

    for (ll i = 1; i <= n; ++i) {
        cin >> A[i];
        S[i] = S[i - 1] + A[i];
    }

    ll rez = 0;

    for (ll i = 1; i <= n; ++i) {
        ll st = i - 1, dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    for (ll i = 1; i <= n; ++i) {
        A[i] = L - A[i];
    }

    reverse(A + 1, A + n + 1);

    for (ll i = 1; i <= n; ++i) {
        S[i] = S[i - 1] + A[i];
    }

    for (ll i = 1; i <= n; ++i) {
        ll st = i - 1, dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    cout << rez << "\n";

    return 0;
}
