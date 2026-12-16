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
        uint64_t mask = 0;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            mask |= (1ULL << b);
        }
        masks[i] = mask;
    }
    
    int q;
    cin >> q;
    
    uint64_t state = 0;
    for (int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        if (op == 0) {
            int index;
            cin >> index;
            cout << ((state & (1ULL << index)) ? 1 : 0) << endl;
        } else {
            int m;
            cin >> m;
            uint64_t mask = masks[m];
            if (op == 1) {
                // set(m)
                state |= mask;
            } else if (op == 2) {
                // clear(m)
                state &= ~mask;
            } else if (op == 3) {
                // flip(m)
                state ^= mask;
            } else if (op == 4) {
                // all(m)
                cout << ((state & mask) == mask ? 1 : 0) << endl;
            } else if (op == 5) {
                // any(m)
                cout << ((state & mask) > 0 ? 1 : 0) << endl;
            } else if (op == 6) {
                // none(m)
                cout << ((state & mask) == 0 ? 1 : 0) << endl;
            } else if (op == 7) {
                // count(m)
                cout << __builtin_popcountll(state & mask) << endl;
            } else if (op == 8) {
                // val(m)
                cout << (state & mask) << endl;
            }
        }
    }
    
    return 0;
}
