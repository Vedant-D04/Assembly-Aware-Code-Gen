#include <bits/stdc++.h>
#define rep(i,n) for(int i = 0; i < (int)(n); i++)
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    string s;
    cin >> n >> s;

    // Try both possible initial states for the first two animals
    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            bool valid = true;
            char d[n];
            d[0] = 'S' + si;
            d[1] = 'S' + ti;

            // Fill the array based on the previous values and the response
            for (int i = 2; i < n; ++i) {
                int ni = (i - 1) % n;
                int nn = (i - 2) % n;
                if (s[ni] == 'o') {
                    d[i] = d[nn] == d[ni] ? d[ni] : (d[ni] == 'S' ? 'W' : 'S');
                } else {
                    d[i] = d[nn] == d[ni] ? (d[ni] == 'S' ? 'W' : 'S') : d[ni];
                }
            }

            // Check if the first two values match the initial assumptions
            if (d[0] == 'S' + si && d[1] == 'S' + ti) {
                for (int i = 0; i < n; ++i) {
                    cout << d[i];
                }
                cout << '\n';
                return 0;
            }
        }
    }

    cout << "-1\n";
}
