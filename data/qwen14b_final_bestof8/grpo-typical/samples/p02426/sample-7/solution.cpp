#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    bitset<64> state;

    int n;
    cin >> n;
    vector<bitset<64>> mask(n);

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        while (k--) {
            int b;
            cin >> b;
            mask[j].set(b);
        }
    }

    int q;
    cin >> q;

    int cmd, i;
    while (q--) {
        cin >> cmd >> i;
        switch (cmd) {
            case 0:
                cout << state.test(i) << '\n';
                break;
            case 1:
                state |= mask[i];
                break;
            case 2:
                state &= ~mask[i];
                break;
            case 3:
                state ^= mask[i];
                break;
            case 4:
                cout << ((state | ~mask[i]) == bitset<64>().set()) << '\n';
                break;
            case 5:
                cout << (state & mask[i]).any() << '\n';
                break;
            case 6:
                cout << (state & mask[i]).none() << '\n';
                break;
            case 7:
                cout << (state & mask[i]).count() << '\n';
                break;
            case 8:
                cout << (state & mask[i]).to_ulong() << '\n';
                break;
        }
    }
}
