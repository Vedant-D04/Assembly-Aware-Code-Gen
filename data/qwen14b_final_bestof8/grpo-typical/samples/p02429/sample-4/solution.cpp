#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> b(k);
    for (int i = 0; i < k; ++i) {
        cin >> b[i];
    }
    
    for (int mask = 0; mask < (1 << k); ++mask) {
        int cnt = 0;
        bool first = true;
        
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                if (!first) {
                    cout << " ";
                }
                cout << b[j];
                cnt += (1 << b[j]);
                first = false;
            }
        }
        
        cout << ":" << cnt << endl;
    }
    
    return 0;
}
