#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void generateSubsets(const vector<int>& T, int subset, int index, vector<int>& currentSubset, vector<vector<int>>& allSubsets) {
    if (index == T.size()) {
        allSubsets.push_back(currentSubset);
        return;
    }
    
    // Include the current element
    currentSubset.push_back(T[index]);
    generateSubsets(T, subset | (1 << T[index]), index + 1, currentSubset, allSubsets);
    currentSubset.pop_back();
    
    // Exclude the current element
    generateSubsets(T, subset, index + 1, currentSubset, allSubsets);
}

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        cin >> T[i];
    }
    
    vector<vector<int>> allSubsets;
    vector<int> currentSubset;
    generateSubsets(T, 0, 0, currentSubset, allSubsets);
    
    sort(allSubsets.begin(), allSubsets.end());
    
    for (const auto& subset : allSubsets) {
        int subsetValue = 0;
        for (int num : subset) {
            subsetValue |= (1 << num);
        }
        
        cout << subsetValue << ": ";
        for (size_t i = 0; i < subset.size(); ++i) {
            cout << subset[i];
            if (i != subset.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
    
    return 0;
}
