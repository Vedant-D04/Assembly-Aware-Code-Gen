#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }

    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_value = 0;
        vector<int> subset_elements;

        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1 << T[j]);
                subset_elements.push_back(T[j]);
            }
        }

        cout << subset_value << ": ";
        for (size_t j = 0; j < subset_elements.size(); ++j) {
            cout << subset_elements[j];
            if (j + 1 < subset_elements.size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    return 0;
}
