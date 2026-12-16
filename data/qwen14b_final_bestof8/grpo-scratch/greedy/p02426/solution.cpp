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
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << endl;
        } else {
            int m;
            cin >> m;
            uint64_t mask = masks[m];
            switch (op) {
                case 1: // set(m)
                    state |= mask;
                    break;
                case 2: // clear(m)
                    state &= ~mask;
                    break;
                case 3: // flip(m)
                    state ^= mask;
                    break;
                case 4: // all(m)
                    cout << ((state & mask) == mask ? 1 : 0) << endl;
                    break;
                case 5: // any(m)
                    cout << ((state & mask) != 0 ? 1 : 0) << endl;
                    break;
                case 6: // none(m)
                    cout << ((state & mask) == 0 ? 1 : 0) << endl;
                    break;
                case 7: // count(m)
                    cout << __builtin_popcountll(state & mask) << endl;
                    break;
                case 8: // val(m)
                    cout << (state & mask) << endl;
                    break;
            }
        }
    }
    
    return 0;
}
