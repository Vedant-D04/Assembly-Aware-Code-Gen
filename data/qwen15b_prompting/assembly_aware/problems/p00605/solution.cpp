#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    while (cin >> n >> k) {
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
        
        bool canPrepare = true;
        for (int i = 0; i < n && canPrepare; ++i) {
            int totalNeeded = 0;
            for (int j = 0; j < k; ++j) {
                totalNeeded += vampire[i][j] * fridge[j];
            }
            if (totalNeeded > fridge[k-1]) {
                canPrepare = false;
            }
        }
        
        cout << (canPrepare ? "Yes" : "No") << endl;
    }
    
    return 0;
}
