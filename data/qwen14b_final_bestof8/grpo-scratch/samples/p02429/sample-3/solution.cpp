#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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
    int totalSubsets = 1 << k;
    for (int mask = 0; mask < totalSubsets; ++mask) {
        int subsetValue = 0;
        vector<int> subsetElements;
        
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subsetValue |= (1 << T[j]);
                subsetElements.push_back(T[j]);
            }
        }
        
        cout << subsetValue << ": ";
        sort(subsetElements.begin(), subsetElements.end());
        for (size_t i = 0; i < subsetElements.size(); ++i) {
            cout << subsetElements[i];
            if (i < subsetElements.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
    
    return 0;
}
