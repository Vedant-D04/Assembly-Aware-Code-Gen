#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    bitset<64> state;

    int n;
    cin >> n;
    vector<bitset<64>> mask(n);

    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        bitset<64> current_mask(0);
        for (int j = 0; j < k; ++j) {
            int b;
            cin >> b;
            current_mask.set(b);
        }
        mask[i] = current_mask;
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; ++i) {
        int cmd, m;
        cin >> cmd >> m;
        switch (cmd) {
            case 0: 
                cout << state[m] << '\n';
                break;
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
                cout << ((state | ~mask[m]).all() ? 1 : 0) << '\n';
                break;
            case 5: 
                cout << ((state & mask[m]).any() ? 1 : 0) << '\n';
                break;
            case 6: 
                cout << ((state & mask[m]).none() ? 1 : 0) << '\n';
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
