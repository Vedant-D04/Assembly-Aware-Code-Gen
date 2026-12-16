#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for (auto &x : T) cin >> x;

    int mask = (1 << k) - 1;
    while (mask >= 0) {
        int subset_sum = 0;
        vector<int> subset;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                subset_sum |= (1 << T[i]);
                subset.push_back(T[i]);
            }
        }
        cout << subset_sum << ": ";
        for (size_t i = 0; i < subset.size(); ++i) {
            if (i > 0) cout << " ";
            cout << subset[i];
        }
        cout << "\n";
        mask--;
    }
    return 0;
}
