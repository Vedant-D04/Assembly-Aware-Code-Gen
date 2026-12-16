#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<ull> masks(n, 0ULL);
    for(int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        while(k--) {
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }

    int q;
    cin >> q;
    ull state = 0ULL;
    while(q--) {
        int op;
        cin >> op;
        if(op == 0) {
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << '\n';
        } else {
            int m;
            cin >> m;
            switch(op) {
                case 1:
                    state |= masks[m];
                    break;
                case 2:
                    state &= ~masks[m];
                    break;
                case 3:
                    state ^= masks[m];
                    break;
                case 4:
                    cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
                    break;
                case 5:
                    cout << ((state & masks[m]) != 0ULL ? 1 : 0) << '\n';
                    break;
                case 6:
                    cout << ((state & masks[m]) == 0ULL ? 1 : 0) << '\n';
                    break;
                case 7:
                    cout << __builtin_popcountll(state & masks[m]) << '\n';
                    break;
                case 8:
                    cout << (state & masks[m]) << '\n';
                    break;
            }
        }
    }

    return 0;
}
