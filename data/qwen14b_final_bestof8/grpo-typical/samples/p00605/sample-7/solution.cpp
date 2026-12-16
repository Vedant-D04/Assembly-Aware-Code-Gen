#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    
    while (cin >> n >> k) {
        if (n == 0 && k == 0) break;
        
        vector<int> fridge(k);
        for (int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }
        
        bool canServe = true;
        for (int i = 0; i < n && canServe; ++i) {
            for (int j = 0; j < k; ++j) {
                int required;
                cin >> required;
                fridge[j] -= required;
                if (fridge[j] < 0) {
                    canServe = false;
                    break;
                }
            }
        }
        
        cout << (canServe ? "Yes" : "No") << '\n';
    }
    return 0;
}
