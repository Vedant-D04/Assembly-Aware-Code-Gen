#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void generateSubsets(const vector<int>& T, int n) {
    int totalSubsets = 1 << T.size();
    for (int mask = 0; mask < totalSubsets; ++mask) {
        vector<int> subset;
        int subsetValue = 0;
        for (int j = 0; j < T.size(); ++j) {
            if (mask & (1 << j)) {
                subset.push_back(T[j]);
                subsetValue |= (1 << T[j]);
            }
        }
        cout << subsetValue << ":";
        for (size_t i = 0; i < subset.size(); ++i) {
            if (i > 0) cout << " ";
            cout << subset[i];
        }
        cout << endl;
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
    
    sort(T.begin(), T.end());
    generateSubsets(T, n);
    
    return 0;
}
