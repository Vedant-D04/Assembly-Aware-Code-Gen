#include <iostream>
#include <bitset>

using namespace std;

int main() {
    bitset<64> state;
    int n, q, k, b, cmd, i;
    
    cin >> n;
    bitset<64> mask[10];
    for (int j = 0; j < n; ++j) {
        cin >> k;
        for (int l = 0; l < k; ++l) {
            cin >> b;
            mask[j].set(b);
        }
    }

    cin >> q;
    for (int j = 0; j < q; ++j) {
        cin >> cmd >> i;
        switch (cmd) {
            case 0: // test(i)
                cout << state.test(i) << '\n';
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
            case 4: { // all(m)
                auto res = (state | ~mask[i]);
                cout << (res.all() ? 1 : 0) << '\n';
                break;
            }
            case 5: { // any(m)
                auto res = (state & mask[i]);
                cout << (res.any() ? 1 : 0) << '\n';
                break;
            }
            case 6: { // none(m)
                auto res = (state & mask[i]);
                cout << (res.none() ? 1 : 0) << '\n';
                break;
            }
            case 7: { // count(m)
                auto res = (state & mask[i]);
                cout << res.count() << '\n';
                break;
            }
            case 8: { // val(m)
                auto res = (state & mask[i]);
                cout << res.to_ulong() << '\n';
                break;
            }
        }
    }
}
