#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printSubset(int d, const vector<int>& subset) {
    cout << d << ": ";
    for (size_t i = 0; i < subset.size(); ++i) {
        if (i > 0) cout << " ";
        cout << subset[i];
    }
    cout << endl;
}

void enumerateSubsets(int n, const vector<int>& T) {
    int subsetCount = 1 << T.size();
    for (int mask = 0; mask < subsetCount; ++mask) {
        int subsetValue = 0;
        vector<int> subsetElements;
        for (int i = 0; i < T.size(); ++i) {
            if (mask & (1 << i)) {
                subsetValue |= (1 << T[i]);
                subsetElements.push_back(T[i]);
            }
        }
        sort(subsetElements.begin(), subsetElements.end());
        printSubset(subsetValue, subsetElements);
    }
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
    enumerateSubsets(n, T);
    return 0;
}
