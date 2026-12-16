#include <iostream>
#include <vector>
#include <string>

using namespace std;

typedef unsigned long long ull;

ull createMask(const vector<int>& bits) {
    ull mask = 0;
    for (int bit : bits) {
        mask |= (1ULL << bit);
    }
    return mask;
}

int main() {
    int n;
    cin >> n;
    
    vector<ull> masks(n);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        vector<int> bits(k);
        for (int j = 0; j < k; ++j) {
            cin >> bits[j];
        }
        masks[i] = createMask(bits);
    }
    
    int q;
    cin >> q;
    ull state = 0;
    
    while (q--) {
        int op;
        cin >> op;
        if (op == 0) {
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << endl;
        } else {
            int m;
            cin >> m;
            ull mask = masks[m];
            switch (op) {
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
                    cout << ((state & mask) != 0 ? 1 : 0) << endl;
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
