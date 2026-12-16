#include <bits/stdc++.h>
using namespace std;

void print_subset(int num, vector<int>& elements) {
    cout << num << ": ";
    for (int i = 0; i < elements.size(); ++i) {
        if (num & (1 << i)) {
            cout << elements[i];
            if (i < elements.size() - 1 && (num & (1 << (i + 1)))) {
                cout << " ";
            }
        }
    }
    cout << "\n";
}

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
        vector<int> subset_elements;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                subset_value |= (1 << T[i]);
                subset_elements.push_back(T[i]);
            }
        }
        sort(subset_elements.begin(), subset_elements.end());
        print_subset(subset_value, subset_elements);
    }

    return 0;
}
