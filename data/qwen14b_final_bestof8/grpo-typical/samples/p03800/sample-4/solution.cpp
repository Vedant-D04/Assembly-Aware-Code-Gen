#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    string s;
    cin >> n >> s;
    
    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            vector<int> d(n);
            d[0] = si;
            d[1] = ti;
            
            bool valid = true;
            for (int i = 0; i < n && valid; ++i) {
                int ni = (i + 1) & (n - 1);
                int nni = (i + 2) & (n - 1);
                d[nni] = d[i] ^ d[ni] ^ (s[ni] == 'x');
                
                // Check if the first two elements match the initial conditions
                valid = (i == n - 2 && d[0] == si && d[1] == ti) || i < n - 2;
            }
            
            if (valid) {
                for (int i = 0; i < n; ++i) {
                    cout << "SW"[d[i]];
                }
                cout << endl;
                return 0;
            }
        }
    }
    
    cout << -1 << '\n';
}
