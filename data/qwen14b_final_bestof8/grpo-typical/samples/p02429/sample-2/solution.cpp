#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }
    
    int total_subsets = 1 << k;
    for (int mask = 0; mask < total_subsets; ++mask) {
        int subset_sum = 0;
        vector<int> subset_elements;
        
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_sum += 1 << b[j];
                subset_elements.push_back(b[j]);
            }
        }
        
        cout << subset_sum << ": ";
        for (size_t j = 0; j < subset_elements.size(); ++j) {
            if (j > 0) cout << " ";
            cout << subset_elements[j];
        }
        cout << endl;
    }
    
    return 0;
}
