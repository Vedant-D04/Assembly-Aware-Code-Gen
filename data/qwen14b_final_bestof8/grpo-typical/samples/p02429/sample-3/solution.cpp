#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k;
    cin >> n;
    cin >> k;
    
    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }
    
    for (int mask = 0; mask < (1 << k); ++mask) {
        int subset_value = 0;
        vector<int> subset_elements;
        
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1 << b[j]);
                subset_elements.push_back(b[j]);
            }
        }
        
        cout << subset_value << ":";
        for (size_t i = 0; i < subset_elements.size(); ++i) {
            if (i > 0) cout << " ";
            cout << subset_elements[i];
        }
        cout << endl;
    }
    
    return 0;
}
