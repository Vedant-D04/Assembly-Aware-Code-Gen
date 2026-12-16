#include <iostream>
#include <vector>

using namespace std;

int main() {
    uint64_t state = 0;
    int n, q;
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

    cin >> q;
    for (int i = 0; i < q; ++i) {
        int cmd, m;
        cin >> cmd >> m;
        switch (cmd) {
            case 0: // test(i)
                cout << ((state & (1ULL << m)) ? 1 : 0) << '\n';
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
                cout << (((state | ~masks[m]) == ~0ULL) ? 1 : 0) << '\n';
                break;
            case 5: // any(m)
                cout << (((state & masks[m]) != 0) ? 1 : 0) << '\n';
                break;
            case 6: // none(m)
                cout << (((state & masks[m]) == 0) ? 1 : 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & masks[m]) << '\n';
                break;
            case 8: // val(m)
                cout << (state & masks[m]) << '\n';
                break;
        }
    }
}
