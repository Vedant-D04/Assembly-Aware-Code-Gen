#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> t(k);
    for (int i = 0; i < k; ++i) {
        cin >> t[i];
    }

    for (int mask = 0; mask < (1 << k); ++mask) {
        int sum = 0;
        vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                sum += (1 << t[j]);
                subset.push_back(t[j]);
            }
        }
        cout << sum << ": ";
        for (size_t j = 0; j < subset.size(); ++j) {
            if (j > 0) cout << " ";
            cout << subset[j];
        }
        cout << "\n";
    }

    return 0;
}
