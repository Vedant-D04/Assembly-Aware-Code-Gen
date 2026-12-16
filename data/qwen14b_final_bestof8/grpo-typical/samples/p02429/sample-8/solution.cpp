#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k;
    cin >> n;
    cin >> k;

    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }

    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int sum = 0;
        vector<int> subset;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                sum += 1 << b[j];
                subset.push_back(b[j]);
            }
        }
        cout << sum << ":";
        for (size_t j = 0; j < subset.size(); ++j) {
            if (j > 0) cout << " ";
            cout << subset[j];
        }
        cout << endl;
    }

    return 0;
}
