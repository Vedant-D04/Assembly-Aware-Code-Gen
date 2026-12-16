#include <iostream>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    uint64_t state = 0;
    int n;
    cin >> n;
    vector<uint64_t> mask(n);

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        uint64_t m = 0;
        for (int i = 0; i < k; ++i) {
            int b;
            cin >> b;
            m |= 1ULL << b;
        }
        mask[j] = m;
    }

    int q;
    cin >> q;
    while (q--) {
        int cmd, i;
        cin >> cmd >> i;
        switch (cmd) {
            case 0: 
                cout << ((state >> i) & 1) << '\n';
                break;
            case 1: 
                state |= mask[i];
                break;
            case 2: 
                state &= ~mask[i];
                break;
            case 3: 
                state ^= mask[i];
                break;
            case 4: 
                cout << ((~mask[i] & state) == 0) << '\n';
                break;
            case 5: 
                cout << ((mask[i] & state) != 0) << '\n';
                break;
            case 6: 
                cout << ((mask[i] & state) == 0) << '\n';
                break;
            case 7: 
                cout << __builtin_popcountll(mask[i] & state) << '\n';
                break;
            case 8: 
                cout << (mask[i] & state) << '\n';
                break;
        }
    }
    return 0;
}
