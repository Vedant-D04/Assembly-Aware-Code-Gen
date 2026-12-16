#include <iostream>
#include <vector>
#include <algorithm>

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

    // Generate all subsets of T
    for (int mask = 0; mask < (1 << k); ++mask) {
        int subset_sum = 0;
        vector<int> subset_elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum |= (1 << T[j]);
                subset_elements.push_back(T[j]);
            }
        }
        cout << subset_sum << ": ";
        sort(subset_elements.begin(), subset_elements.end());
        for (size_t j = 0; j < subset_elements.size(); ++j) {
            if (j > 0) {
                cout << " ";
            }
            cout << subset_elements[j];
        }
        cout << "\n";
    }

    return 0;
}
