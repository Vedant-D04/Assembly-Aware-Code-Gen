#include <iostream>
#include <vector>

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
            case 0: // test(i)
                cout << ((state >> i) & 1) << '\n';
                break;
            case 1: // set(m)
                state |= mask[i];
                break;
            case 2: // clear(m)
                state &= ~mask[i];
                break;
            case 3: // flip(m)
                state ^= mask[i];
                break;
            case 4: // all(m)
                cout << ((state | ~mask[i]) == ~0ULL) << '\n';
                break;
            case 5: // any(m)
                cout << ((state & mask[i]) != 0) << '\n';
                break;
            case 6: // none(m)
                cout << ((state & mask[i]) == 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & mask[i]) << '\n';
                break;
            case 8: // val(m)
                cout << (state & mask[i]) << '\n';
                break;
        }
    }
}
