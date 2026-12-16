#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void print_subset(int d, const vector<int>& elements) {
    cout << d << ": ";
    for (size_t i = 0; i < elements.size(); ++i) {
        if (i > 0) cout << " ";
        cout << elements[i];
    }
    cout << "\n";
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
        vector<int> subset;
        int subset_value = 0;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset.push_back(T[j]);
                subset_value |= (1 << T[j]);
            }
        }
        print_subset(subset_value, subset);
    }
    
    return 0;
}
