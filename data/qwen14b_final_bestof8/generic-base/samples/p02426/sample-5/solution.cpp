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
        while (k--) {
            int bit;
            cin >> bit;
            mask |= (1ULL << bit);
        }
        masks[i] = mask;
    }

    int q;
    cin >> q;
    uint64_t state = 0;
    while (q--) {
        int op, m;
        cin >> op >> m;
        switch (op) {
            case 0: // test(i)
                cout << ((state & (1ULL << m)) ? 1 : 0) << '\n';
                break;
            case 1: // set(m)
                state |= masks[m];
                break;
            case 2: // clear(m)
                state &= ~masks[m];
                break;
            case 3: // flip(m)
                state ^= masks[m];
                break;
            case 4: // all(m)
                cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
                break;
            case 5: // any(m)
                cout << ((state & masks[m]) ? 1 : 0) << '\n';
                break;
            case 6: // none(m)
                cout << ((state & masks[m]) == 0 ? 1 : 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & masks[m]) << '\n';
                break;
            case 8: // val(m)
                cout << (state & masks[m]) << '\n';
                break;
        }
    }

    return 0;
}
