#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    
    while(cin >> n >> k) {
        if(n == 0 && k == 0) break;
        
        vector<int> a(k, 0);
        int t;
        
        for(int i = 0; i < k; i++) {
            cin >> t;
            a[i] = t;
        }
        
        bool can_prepare = true;
        
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < k; j += 4) {
                if(j + 3 < k) {
                    cin >> t;
                    a[j] -= t;
                    cin >> t;
                    a[j + 1] -= t;
                    cin >> t;
                    a[j + 2] -= t;
                    cin >> t;
                    a[j + 3] -= t;
                } else if(j + 2 < k) {
                    cin >> t;
                    a[j] -= t;
                    cin >> t;
                    a[j + 1] -= t;
                    cin >> t;
                    a[j + 2] -= t;
                } else if(j + 1 < k) {
                    cin >> t;
                    a[j] -= t;
                    cin >> t;
                    a[j + 1] -= t;
                } else {
                    cin >> t;
                    a[j] -= t;
                }
            }
            
            for(int j = 0; j < k; j++) {
                if(a[j] < 0) {
                    can_prepare = false;
                    break;
                }
            }
            
            if(!can_prepare) break;
        }
        
        cout << (can_prepare ? "Yes" : "No") << '\n';
    }
    
    return 0;
}
