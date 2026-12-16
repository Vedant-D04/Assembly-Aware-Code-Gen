#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<uint64_t> state(1, 0);
    vector<vector<int>> masks;

    int n;
    cin >> n;
    masks.resize(n);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        masks[i].resize(k);
        for (int j = 0; j < k; ++j) {
            cin >> masks[i][j];
        }
    }

    vector<uint64_t> mask_bits(n, 0);
    vector<uint64_t> mask_negation(n, 0);

    for (int i = 0; i < n; ++i) {
        for (int bit : masks[i]) {
            mask_bits[i] |= (1ULL << bit);
        }
        mask_negation[i] = ~mask_bits[i];
    }

    int q;
    cin >> q;

    while (q--) {
        int cmd, m;
        cin >> cmd >> m;

        switch (cmd) {
            case 0: // test(i)
                cout << ((state[0] & (1ULL << m)) != 0) << '\n';
                break;
            case 1: // set(m)
                state[0] |= mask_bits[m];
                break;
            case 2: // clear(m)
                state[0] &= mask_negation[m];
                break;
            case 3: // flip(m)
                state[0] ^= mask_bits[m];
                break;
            case 4: { // all(m)
                uint64_t tmp = state[0] | mask_negation[m];
                cout << (tmp == ~0ULL) << '\n';
                break;
            }
            case 5: // any(m)
                cout << ((state[0] & mask_bits[m]) != 0) << '\n';
                break;
            case 6: // none(m)
                cout << ((state[0] & mask_bits[m]) == 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state[0] & mask_bits[m]) << '\n';
                break;
            case 8: // val(m)
                cout << (state[0] & mask_bits[m]) << '\n';
                break;
        }
    }
}
