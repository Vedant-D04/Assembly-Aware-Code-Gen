#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int subset, const vector<int>& elements) {
    vector<int> subsetElements;
    for (int i = 0; i < elements.size(); ++i) {
        if (subset & (1 << i)) {
            subsetElements.push_back(elements[i]);
        }
    }
    cout << subset << ":";
    for (size_t i = 0; i < subsetElements.size(); ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << subsetElements[i];
    }
    cout << "\n";
}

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

    int totalSubsets = 1 << k;
    for (int subset = 0; subset < totalSubsets; ++subset) {
        printSubset(subset, T);
    }

    return 0;
}
