#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }
    
    // Generate all subsets of T
    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_value = 0;
        vector<int> elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1 << T[j]);
                elements.push_back(T[j]);
            }
        }
        // Sort the elements to ensure ascending order
        sort(elements.begin(), elements.end());
        // Print the subset
        cout << subset_value << ":";
        for (size_t j = 0; j < elements.size(); ++j) {
            if (j > 0) {
                cout << " ";
            }
            cout << elements[j];
        }
        cout << "\n";
    }
    return 0;
}
