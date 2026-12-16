#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    string s;
    cin >> n >> s;
    
    // Try both possible assignments for the first two animals
    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            vector<int> d(n);
            d[0] = si;
            d[1] = ti;
            
            // Update the rest of the array
            for (int i = 0; i < n; ++i) {
                int ni = (i + 1) % n;
                int nni = (i + 2) % n;
                d[nni] = d[i] ^ d[ni] ^ (s[ni] == 'x');
            }
            
            // Check if the last element matches the first one
            if (d[0] == si && d[1] == ti) {
                for (int i = 0; i < n; ++i) {
                    cout << (d[i] ? 'W' : 'S');
                }
                cout << '\n';
                return 0;
            }
        }
    }
    
    cout << "-1\n";
    return 0;
}
