#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    bitset<64> state;

    int n;
    cin >> n;
    vector<bitset<64>> mask(n);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            mask[i].set(b);
        }
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; ++i) {
        int cmd, m;
        cin >> cmd >> m;
        switch (cmd) {
            case 0: // test(i)
                cout << state[m] << '\n';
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
                cout << ((state | ~mask[m]) == bitset<64>().set()) << '\n';
                break;
            case 5: // any(m)
                cout << (state & mask[m]).any() << '\n';
                break;
            case 6: // none(m)
                cout << (state & mask[m]).none() << '\n';
                break;
            case 7: // count(m)
                cout << (state & mask[m]).count() << '\n';
                break;
            case 8: // val(m)
                cout << (state & mask[m]).to_ulong() << '\n';
                break;
        }
    }

    return 0;
}
