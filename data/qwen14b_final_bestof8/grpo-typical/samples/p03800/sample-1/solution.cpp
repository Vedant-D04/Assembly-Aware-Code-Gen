#include <bits/stdc++.h>
#define rep(i,n) for(int i = 0; i < (int)(n); i++)
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    string s;
    cin >> n >> s;
    rep(si, 2) rep(ti, 2) {
        vector<int> d(n);
        d[0] = si;
        d[1] = ti;
        rep(i, n) {
            int ni = (i + 1) % n, nni = (i + 2) % n;
            d[nni] = d[i] ^ d[ni] ^ (s[ni] == 'x');
        }
        if (d[0] == si && d[1] == ti) {
            rep(i, n) {
                cout << "SW"[d[i]];
            }
            cout << endl;
            return 0;
        }
    }
    cout << -1 << '\n';
}
