#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<uint64_t> masks(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        while (k--) {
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
        uint64_t arg;
        cin >> op >> arg;

        switch (op) {
            case 0: // test(i)
                cout << ((state & (1ULL << arg)) ? 1 : 0) << '\n';
                break;
            case 1: // set(m)
                state |= masks[arg];
                break;
            case 2: // clear(m)
                state &= ~masks[arg];
                break;
            case 3: // flip(m)
                state ^= masks[arg];
                break;
            case 4: // all(m)
                cout << (((state & masks[arg]) == masks[arg]) ? 1 : 0) << '\n';
                break;
            case 5: // any(m)
                cout << ((state & masks[arg]) ? 1 : 0) << '\n';
                break;
            case 6: // none(m)
                cout << (((state & masks[arg]) == 0) ? 1 : 0) << '\n';
                break;
            case 7: // count(m)
                cout << __builtin_popcountll(state & masks[arg]) << '\n';
                break;
            case 8: // val(m)
                cout << (state & masks[arg]) << '\n';
                break;
        }
    }

    return 0;
}
