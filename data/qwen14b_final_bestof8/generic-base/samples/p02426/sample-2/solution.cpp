#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<uint64_t> masks(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        while (k--) {
            int b;
            cin >> b;
            masks[i] |= 1ULL << b;
        }
    }

    int q;
    cin >> q;

    uint64_t state = 0;
    while (q--) {
        int op, m;
        cin >> op >> m;

        if (op == 0) {
            // test(i)
            cout << ((state & (1ULL << m)) ? 1 : 0) << '\n';
        } else if (op == 1) {
            // set(m)
            state |= masks[m];
        } else if (op == 2) {
            // clear(m)
            state &= ~masks[m];
        } else if (op == 3) {
            // flip(m)
            state ^= masks[m];
        } else if (op == 4) {
            // all(m)
            cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
        } else if (op == 5) {
            // any(m)
            cout << ((state & masks[m]) ? 1 : 0) << '\n';
        } else if (op == 6) {
            // none(m)
            cout << ((state & masks[m]) == 0 ? 1 : 0) << '\n';
        } else if (op == 7) {
            // count(m)
            cout << __builtin_popcountll(state & masks[m]) << '\n';
        } else if (op == 8) {
            // val(m)
            cout << (state & masks[m]) << '\n';
        }
    }

    return 0;
}
