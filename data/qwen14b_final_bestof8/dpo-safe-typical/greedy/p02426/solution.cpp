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
        for (int i = 0; i < k; ++i) {
            int b;
            cin >> b;
            mask[j].set(b);
        }
    }

    int q;
    cin >> q;
    vector<pair<int, int>> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i].first >> queries[i].second;
    }

    for (const auto& [cmd, i] : queries) {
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
                cout << ((state | ~mask[i]) == bitset<64>(~0)) << '\n';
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

    return 0;
}
