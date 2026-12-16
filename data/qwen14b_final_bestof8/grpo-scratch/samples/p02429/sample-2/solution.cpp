#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int num, const vector<int>& elements) {
    cout << num << ":";
    for (int i = 0; i < elements.size(); ++i) {
        if (num & (1 << i)) {
            cout << " " << elements[i];
        }
    }
    cout << endl;
}

void enumerateSubsets(int n, int k, const vector<int>& T) {
    vector<int> elements(n);
    for (int i = 0; i < n; ++i) {
        elements[i] = i;
    }

    vector<bool> subset(T.begin(), T.end());
    vector<int> subsetIndices;
    for (int i = 0; i < n; ++i) {
        if (subset[i]) {
            subsetIndices.push_back(i);
        }
    }

    int totalSubsets = 1 << subsetIndices.size();
    for (int mask = 0; mask < totalSubsets; ++mask) {
        int num = 0;
        vector<int> currentSubset;
        for (int j = 0; j < subsetIndices.size(); ++j) {
            if (mask & (1 << j)) {
                num |= (1 << subsetIndices[j]);
                currentSubset.push_back(subsetIndices[j]);
            }
        }
        sort(currentSubset.begin(), currentSubset.end());
        printSubset(num, currentSubset);
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }
    enumerateSubsets(n, k, T);
    return 0;
}
