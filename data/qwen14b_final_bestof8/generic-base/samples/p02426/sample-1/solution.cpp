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

    uint64_t state = 0;
    int q;
    cin >> q;
    while (q--) {
        int op;
        uint64_t m;
        cin >> op >> m;
        switch (op) {
            case 0: // test(i)
                cout << ((state & (1ULL << m)) ? 1 : 0) << endl;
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
                cout << ((state & masks[m]) == masks[m] ? 1 : 0) << endl;
                break;
            case 5: // any(m)
                cout << ((state & masks[m]) ? 1 : 0) << endl;
                break;
            case 6: // none(m)
                cout << ((state & masks[m]) == 0 ? 1 : 0) << endl;
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & masks[m]) << endl;
                break;
            case 8: // val(m)
                cout << (state & masks[m]) << endl;
                break;
        }
    }

    return 0;
}
