#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<uint64_t> masks(n, 0);
    
    // Read masks
    for(int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }
    
    int q;
    cin >> q;
    
    uint64_t state = 0;
    
    for(int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        if(op == 0) {
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << endl;
        } else {
            int m;
            cin >> m;
            uint64_t mask = masks[m];
            switch(op) {
                case 1: // set
                    state |= mask;
                    break;
                case 2: // clear
                    state &= ~mask;
                    break;
                case 3: // flip
                    state ^= mask;
                    break;
                case 4: // all
                    cout << ((state & mask) == mask ? 1 : 0) << endl;
                    break;
                case 5: // any
                    cout << ((state & mask) > 0 ? 1 : 0) << endl;
                    break;
                case 6: // none
                    cout << ((state & mask) == 0 ? 1 : 0) << endl;
                    break;
                case 7: // count
                    cout << __builtin_popcountll(state & mask) << endl;
                    break;
                case 8: // val
                    cout << (state & mask) << endl;
                    break;
            }
        }
    }
    
    return 0;
}
