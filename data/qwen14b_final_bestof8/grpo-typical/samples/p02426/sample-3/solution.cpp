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
        for (int b = 0; b < k; ++b) {
            int index;
            cin >> index;
            mask[j].set(index);
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int cmd, m;
        cin >> cmd >> m;
        switch (cmd) {
            case 0: {
                int i = m;
                cout << state.test(i) << '\n';
                break;
            }
            case 1: 
                state |= mask[m];
                break;
            case 2: 
                state &= ~mask[m];
                break;
            case 3: 
                state ^= mask[m];
                break;
            case 4: 
                cout << ((state | ~mask[m]) == bitset<64>().set()) << '\n';
                break;
            case 5: 
                cout << (state & mask[m]).any() << '\n';
                break;
            case 6: 
                cout << (state & mask[m]).none() << '\n';
                break;
            case 7: 
                cout << (state & mask[m]).count() << '\n';
                break;
            case 8: 
                cout << (state & mask[m]).to_ulong() << '\n';
                break;
        }
    }

    return 0;
}
