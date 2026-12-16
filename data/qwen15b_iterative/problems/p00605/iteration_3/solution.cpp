#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, k;
    while (cin >> n >> k && n != 0) {
        vector<int> fridge(k);
        vector<vector<int>> vampire(n, vector<int>(k));
        
        for (int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }
        
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                cin >> vampire[i][j];
            }
        }
        
        // Sort the fridge and vampire vectors
        sort(fridge.begin(), fridge.end());
        sort(vampire.begin(), vampire.end());
        
        bool canPrepare = true;
        for (int i = 0; i < n; ++i) {
            int totalNeeded = 0;
            for (int j = 0; j < k; ++j) {
                totalNeeded += vampire[i][j] * fridge[j];
            }
            if (totalNeeded > fridge[k - 1]) {
                canPrepare = false;
                break;
            }
        }
        
        cout << (canPrepare ? "Yes" : "No") << endl;
    }
    
    return 0;
}
