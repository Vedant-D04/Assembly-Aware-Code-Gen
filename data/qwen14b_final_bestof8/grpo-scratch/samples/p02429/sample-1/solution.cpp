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
    cout << subset << ": ";
    for (size_t i = 0; i < subsetElements.size(); ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << subsetElements[i];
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
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                subset |= (1 << T[i]);
            }
        }
        printSubset(subset, T);
    }
    
    return 0;
}
