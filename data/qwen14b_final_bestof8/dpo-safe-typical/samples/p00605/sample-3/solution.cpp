#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    while (cin >> n >> k) {
        if (n == 0 && k == 0) break;
        
        vector<int> fridge(k);
        for (int i = 0; i < k; ++i) cin >> fridge[i];
        
        bool canPrepare = true;
        for (int i = 0; i < n; ++i) {
            int needed[k];
            for (int j = 0; j < k; ++j) cin >> needed[j];
            
            for (int j = 0; j < k; ++j) {
                fridge[j] -= needed[j];
                if (fridge[j] < 0) {
                    canPrepare = false;
                    break;
                }
            }
            if (!canPrepare) break;
        }
        
        cout << (canPrepare ? "Yes" : "No") << '\n';
    }
    return 0;
}
