#include <iostream>
#include <bitset>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<bitset<64>> states(n);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        string bits;
        cin >> bits;
        for (int j = 0; j < k; ++j) {
            states[i][bits[j] - '0'] = 1;
        }
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int op;
        cin >> op;
        
        switch (op) {
            case 0: // test(i)
                int i;
                cin >> i;
                cout << states[i].to_ulong() & (1ULL << i) ? 1 : 0 << endl;
                break;
            case 1: // set(m)
                int m;
                cin >> m;
                states[m] |= (1ULL << i);
                break;
            case 2: // clear(m)
                int m;
                cin >> m;
                states[m] &= ~(1ULL << i);
                break;
            case 3: // flip(m)
                int m;
                cin >> m;
                states[m] ^= (1ULL << i);
                break;
            case 4: // all(m)
                int m;
                cin >> m;
                cout << (states[m].to_ulong() == (1ULL << n)) ? 1 : 0 << endl;
                break;
            case 5: // any(m)
                int m;
                cin >> m;
                cout << (states[m].to_ulong() != 0) ? 1 : 0 << endl;
                break;
            case 6: // none(m)
                int m;
                cin >> m;
                cout << (states[m].to_ulong() == 0) ? 1 : 0 << endl;
                break;
            case 7: // count(m)
                int m;
                cin >> m;
                cout << __builtin_popcountll(states[m].to_ulong()) << endl;
                break;
            case 8: // val(m)
                int m;
                cin >> m;
                cout << states[m].to_ulong() << endl;
                break;
        }
    }
    
    return 0;
}
