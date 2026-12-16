#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<uint64_t> masks(n);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        uint64_t mask = 0;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            mask |= (1ULL << b);
        }
        masks[i] = mask;
    }

    uint64_t state = 0;

    int q;
    cin >> q;
    while (q--) {
        int op;
        cin >> op;
        if (op == 0) {
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << '\n';
        } else {
            int m;
            cin >> m;
            uint64_t mask = masks[m];
            if (op == 1) {
                state |= mask;
            } else if (op == 2) {
                state &= ~mask;
            } else if (op == 3) {
                state ^= mask;
            } else if (op == 4) {
                cout << ((state & mask) == mask ? 1 : 0) << '\n';
            } else if (op == 5) {
                cout << ((state & mask) != 0 ? 1 : 0) << '\n';
            } else if (op == 6) {
                cout << ((state & mask) == 0 ? 1 : 0) << '\n';
            } else if (op == 7) {
                cout << __builtin_popcountll(state & mask) << '\n';
            } else if (op == 8) {
                cout << (state & mask) << '\n';
            }
        }
    }

    return 0;
}
