#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    while(cin >> n >> k && (n != 0 || k != 0)) {
        vector<int> fridge(k);
        for(int i = 0; i < k; ++i) {
            cin >> fridge[i];
        }

        bool possible = true;
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < k; ++j) {
                int needed;
                cin >> needed;
                fridge[j] -= needed;
                if(fridge[j] < 0) {
                    possible = false;
                    break;
                }
            }
            if(!possible) break;
        }

        cout << (possible ? "Yes\n" : "No\n");
    }
    return 0;
}
