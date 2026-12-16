#include <iostream>
#include <vector>
#include <bitset>
#include <immintrin.h>

using namespace std;

int main() {
    bitset<64> state;

    int n;
    cin >> n;
    vector<unsigned long long> mask(n);

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        unsigned long long m = 0;
        for (int i = 0; i < k; ++i) {
            int b;
            cin >> b;
            m |= (1ULL << b);
        }
        mask[j] = m;
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; ++i) {
        int cmd, idx;
        cin >> cmd >> idx;
        switch (cmd) {
            case 0: // test(i)
                cout << state.test(idx) << '\n';
                break;
            case 1: // set(m)
                state |= mask[idx];
                break;
            case 2: // clear(m)
                state &= ~mask[idx];
                break;
            case 3: // flip(m)
                state ^= mask[idx];
                break;
            case 4: // all(m)
                cout << ((state | ~mask[idx]).all()) << '\n';
                break;
            case 5: // any(m)
                cout << ((state & mask[idx]).any()) << '\n';
                break;
            case 6: // none(m)
                cout << ((state & mask[idx]).none()) << '\n';
                break;
            case 7: // count(m)
                cout << (state & mask[idx]).count() << '\n';
                break;
            case 8: // val(m)
                cout << (state & mask[idx]).to_ullong() << '\n';
                break;
        }
    }

    return 0;
}
