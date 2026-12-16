#include <iostream>
#include <vector>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ull> masks(n);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        ull mask = 0;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            mask |= (1ULL << b);
        }
        masks[i] = mask;
    }

    int q;
    cin >> q;

    ull state = 0;
    for (int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        if (op == 0) {
            int idx;
            cin >> idx;
            cout << ((state & (1ULL << idx)) ? 1 : 0) << '\n';
        } else {
            int m;
            cin >> m;
            ull mask = masks[m];
            switch (op) {
                case 1:
                    state |= mask;
                    break;
                case 2:
                    state &= ~mask;
                    break;
                case 3:
                    state ^= mask;
                    break;
                case 4:
                    cout << ((state & mask) == mask ? 1 : 0) << '\n';
                    break;
                case 5:
                    cout << ((state & mask) != 0 ? 1 : 0) << '\n';
                    break;
                case 6:
                    cout << ((state & mask) == 0 ? 1 : 0) << '\n';
                    break;
                case 7:
                    cout << __builtin_popcountll(state & mask) << '\n';
                    break;
                case 8:
                    cout << (state & mask) << '\n';
                    break;
            }
        }
    }

    return 0;
}
