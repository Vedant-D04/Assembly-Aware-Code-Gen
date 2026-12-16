#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    bitset<64> state;

    int n;
    cin >> n;
    vector<bitset<64>> masks(n);

    // Precompute the masks
    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        for (int b = 0; b < k; ++b) {
            int bit;
            cin >> bit;
            masks[j].set(bit);
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int cmd, i;
        cin >> cmd >> i;
        switch (cmd) {
            case 0: 
                cout << state.test(i) << '\n';
                break;
            case 1: 
                state |= masks[i];
                break;
            case 2: 
                state &= ~masks[i];
                break;
            case 3: 
                state ^= masks[i];
                break;
            case 4: 
                cout << ((state | ~masks[i]).all()) << '\n';
                break;
            case 5: 
                cout << ((state & masks[i]).any()) << '\n';
                break;
            case 6: 
                cout << ((state & masks[i]).none()) << '\n';
                break;
            case 7: 
                cout << (state & masks[i]).count() << '\n';
                break;
            case 8: 
                cout << (state & masks[i]).to_ulong() << '\n';
                break;
        }
    }

    return 0;
}
