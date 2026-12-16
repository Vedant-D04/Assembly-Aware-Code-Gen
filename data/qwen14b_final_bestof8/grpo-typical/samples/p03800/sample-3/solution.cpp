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
    for (int si = 0; si <= 1; ++si) {
        for (int ti = 0; ti <= 1; ++ti) {
            vector<int> d(n);
            d[0] = si;
            d[1] = ti;

            // Assign species based on the responses
            for (int i = 0; i < n; ++i) {
                int ni = (i + 1) % n;
                int nni = (i + 2) % n;
                if (s[ni] == 'o') {
                    d[nni] = d[i] == d[ni];
                } else {
                    d[nni] = d[i] != d[ni];
                }
            }

            // Check if the assignment is consistent
            if (d[0] == si && d[1] == ti) {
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
