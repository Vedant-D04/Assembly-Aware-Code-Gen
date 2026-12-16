#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ull> masks(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }

    int q;
    cin >> q;
    while (q--) {
        int op;
        ull arg;
        cin >> op >> arg;
        if (op == 0) {
            // test(i)
            cout << ((masks[arg >> 6] & (1ULL << (arg & 63))) ? 1 : 0) << '\n';
        } else if (op == 1) {
            // set(m)
            masks[arg] |= masks[arg];
        } else if (op == 2) {
            // clear(m)
            masks[arg] &= ~masks[arg];
        } else if (op == 3) {
            // flip(m)
            masks[arg] ^= masks[arg];
        } else if (op == 4) {
            // all(m)
            cout << ((masks[arg] & masks[arg]) == masks[arg] ? 1 : 0) << '\n';
        } else if (op == 5) {
            // any(m)
            cout << ((masks[arg] & masks[arg]) != 0 ? 1 : 0) << '\n';
        } else if (op == 6) {
            // none(m)
            cout << ((masks[arg] & masks[arg]) == 0 ? 1 : 0) << '\n';
        } else if (op == 7) {
            // count(m)
            cout << __builtin_popcountll(masks[arg]) << '\n';
        } else if (op == 8) {
            // val(m)
            cout << masks[arg] << '\n';
        }
    }

    return 0;
}
