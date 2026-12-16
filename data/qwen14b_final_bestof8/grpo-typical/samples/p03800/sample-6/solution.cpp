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
            bool valid = true;
            char prev = si ? 'W' : 'S';
            char curr = ti ? 'W' : 'S';
            
            for (int i = 0; i < n; ++i) {
                char next = (i == n-1) ? prev : ((i == 0) ? curr : s[i]);
                if (s[i] == 'o') {
                    valid &= (prev == curr);
                } else {
                    valid &= (prev != curr);
                }
                prev = curr;
                curr = next;
            }
            
            if (valid) {
                cout << string(n, prev);
                cout << endl;
                return 0;
            }
        }
    }
    
    cout << -1 << '\n';
}
