#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int subset, const vector<int>& elements) {
    cout << subset << ": ";
    bool first = true;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (subset & (1 << i)) {
            if (!first) {
                cout << " ";
            }
            cout << elements[i];
            first = false;
        }
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;

    int k;
    cin >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }

    // Sort T to ensure the elements are in ascending order
    sort(T.begin(), T.end());

    // Generate all subsets of T
    int max_subset = 1 << k;
    for (int subset = 0; subset < max_subset; ++subset) {
        int subset_value = 0;
        for (int j = 0; j < k; ++j) {
            if (subset & (1 << j)) {
                subset_value |= (1 << T[j]);
            }
        }
        printSubset(subset_value, T);
    }

    return 0;
}
