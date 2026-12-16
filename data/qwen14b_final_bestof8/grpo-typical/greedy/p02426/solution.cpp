#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    unsigned long long state = 0;
    int n;
    cin >> n;
    vector<unsigned long long> mask(n);

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        unsigned long long m = 0;
        for (int i = 0; i < k; ++i) {
            int b;
            cin >> b;
            m |= (1ULL << b);
        }
        mask[j] = m;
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
                cout << ((state >> i) & 1) << '\n';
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
                cout << ((state | ~mask[i]) == ~0ULL) << '\n';
                break;
            case 5: 
                cout << ((state & mask[i]) != 0) << '\n';
                break;
            case 6: 
                cout << ((state & mask[i]) == 0) << '\n';
                break;
            case 7: 
                cout << __builtin_popcountll(state & mask[i]) << '\n';
                break;
            case 8: 
                cout << (state & mask[i]) << '\n';
                break;
        }
    }

    return 0;
}
