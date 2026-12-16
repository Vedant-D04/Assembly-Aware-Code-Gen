#include <iostream>
using namespace std;

const int MAX_N = 100;
const int MAX_K = 100;

int main() {
    int n, k;
    while (true) {
        cin >> n >> k;
        if (n == 0 && k == 0) break;
        
        int available[MAX_K];
        for (int i = 0; i < k; ++i) {
            cin >> available[i];
        }
        
        bool can_satisfy = true;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                int required;
                cin >> required;
                available[j] -= required;
                if (available[j] < 0) {
                    can_satisfy = false;
                    break;
                }
            }
            if (!can_satisfy) break;
        }
        
        cout << (can_satisfy ? "Yes" : "No") << "\n";
    }
    return 0;
}
