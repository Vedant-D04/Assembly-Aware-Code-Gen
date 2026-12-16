#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int k;
    cin >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }

    // Generate all subsets of T
    int max_subset = (1 << k);
    for (int mask = 0; mask < max_subset; ++mask) {
        ull subset_value = 0;
        vector<int> elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1ULL << T[j]);
                elements.push_back(T[j]);
            }
        }
        cout << subset_value << ": ";
        for (size_t j = 0; j < elements.size(); ++j) {
            if (j > 0) {
                cout << ' ';
            }
            cout << elements[j];
        }
        cout << '\n';
    }

    return 0;
}
