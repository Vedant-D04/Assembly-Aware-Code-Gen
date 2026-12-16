#include <bits/stdc++.h>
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
            bool valid = true;

            for (int i = 0; i < n; ++i) {
                int ni = (i + 1) % n;
                int nni = (i + 2) % n;
                d[nni] = d[i] ^ d[ni] ^ (s[ni] == 'x');
                if (d[nni] != (s[nni] == 'x')) {
                    valid = false;
                    break;
                }
            }

            if (valid && d[0] == si && d[1] == ti) {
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
