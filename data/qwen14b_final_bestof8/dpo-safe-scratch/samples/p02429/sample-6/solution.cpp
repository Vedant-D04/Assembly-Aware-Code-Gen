#include <bits/stdc++.h>
using namespace std;

void print_subset(int num, const vector<int>& elements) {
    cout << num << ":";
    for (size_t i = 0; i < elements.size(); ++i) {
        if (num & (1 << i)) {
            cout << " " << elements[i];
        }
    }
    cout << "\n";
}

int main() {
    int n, k;
    cin >> n;
    cin >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }

    // Generate all subsets of T
    int max_subset = (1 << k) - 1;
    for (int mask = 0; mask <= max_subset; ++mask) {
        int subset_value = 0;
        vector<int> subset_elements;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                subset_value |= (1 << T[i]);
                subset_elements.push_back(T[i]);
            }
        }
        print_subset(subset_value, subset_elements);
    }

    return 0;
}
