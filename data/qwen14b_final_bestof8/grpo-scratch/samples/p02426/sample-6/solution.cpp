#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<uint64_t> masks(n, 0);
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
                state |= mask;
            } else if (op == 2) {
                state &= ~mask;
            } else if (op == 3) {
                state ^= mask;
            } else if (op == 4) {
                cout << ((state & mask) == mask ? 1 : 0) << endl;
            } else if (op == 5) {
                cout << ((state & mask) ? 1 : 0) << endl;
            } else if (op == 6) {
                cout << (((state & mask) == 0) ? 1 : 0) << endl;
            } else if (op == 7) {
                cout << __builtin_popcountll(state & mask) << endl;
            } else if (op == 8) {
                cout << (state & mask) << endl;
            }
        }
    }
    
    return 0;
}
