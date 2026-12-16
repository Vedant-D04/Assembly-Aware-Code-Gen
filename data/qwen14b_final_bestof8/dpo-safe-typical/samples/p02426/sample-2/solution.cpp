#include <iostream>
#include <vector>
#include <bitset>
#include <cstdint>

using namespace std;

int main() {
    uint64_t state = 0;
    int n;
    cin >> n;
    vector<uint64_t> mask(n, 0);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        while (k--) {
            int b;
            cin >> b;
            mask[i] |= (1ULL << b);
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int cmd, m;
        cin >> cmd >> m;
        switch (cmd) {
            case 0: // test(i)
                cout << ((state >> m) & 1) << '\n';
                break;
            case 1: // set(m)
                state |= mask[m];
                break;
            case 2: // clear(m)
                state &= ~mask[m];
                break;
            case 3: // flip(m)
                state ^= mask[m];
                break;
            case 4: // all(m)
                cout << (uint32_t)((state & mask[m]) == mask[m]) << '\n';
                break;
            case 5: // any(m)
                cout << (uint32_t)((state & mask[m]) != 0) << '\n';
                break;
            case 6: // none(m)
                cout << (uint32_t)((state & mask[m]) == 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & mask[m]) << '\n';
                break;
            case 8: // val(m)
                cout << (state & mask[m]) << '\n';
                break;
        }
    }
}
