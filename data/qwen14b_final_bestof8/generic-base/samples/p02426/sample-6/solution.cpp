#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<uint64_t> masks(n);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        masks[i] = 0;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }

    int q;
    cin >> q;
    uint64_t state = 0;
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
            if (op == 1) {
                state |= masks[m];
            } else if (op == 2) {
                state &= ~masks[m];
            } else if (op == 3) {
                state ^= masks[m];
            } else if (op == 4) {
                cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
            } else if (op == 5) {
                cout << ((state & masks[m]) != 0 ? 1 : 0) << '\n';
            } else if (op == 6) {
                cout << ((state & masks[m]) == 0 ? 1 : 0) << '\n';
            } else if (op == 7) {
                cout << __builtin_popcountll(state & masks[m]) << '\n';
            } else if (op == 8) {
                cout << (state & masks[m]) << '\n';
            }
        }
    }
    return 0;
}
