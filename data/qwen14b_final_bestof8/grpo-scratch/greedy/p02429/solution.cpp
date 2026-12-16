#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int subset, const vector<int>& elements) {
    cout << subset << ": ";
    vector<int> subsetElements;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (subset & (1 << i)) {
            subsetElements.push_back(elements[i]);
        }
    }
    sort(subsetElements.begin(), subsetElements.end());
    for (size_t i = 0; i < subsetElements.size(); ++i) {
        cout << subsetElements[i];
        if (i < subsetElements.size() - 1) {
            cout << " ";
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

    // Generate all subsets of T
    for (int mask = 0; mask < (1 << k); ++mask) {
        int subset = 0;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset |= (1 << T[j]);
            }
        }
        printSubset(subset, T);
    }

    return 0;
}
