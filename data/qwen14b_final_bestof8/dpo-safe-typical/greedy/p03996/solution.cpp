#include <iostream>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    int aa[q];
    for(int i = 0; i < q; i++) {
        cin >> aa[i];
        aa[i]--;
    }

    int b[m] = {0};
    int d[m] = {0};
    int e[m] = {0};
    int c = 0;
    int v[n][m];

    for(int i = q - 1; i >= 0; i--) {
        int a = aa[i];
        if(b[a] == 0) {
            d[a] = c;
            e[c] = a;
            c++;
        }
        if(b[a] < n) {
            if(d[a] == 0 || b[a] < b[e[d[a] - 1]]) {
                v[b[a]][b[a]] = a;
                b[a]++;
            }
        }
    }

    bool f[m] = {0};
    for(int i = 0; i < b[0]; i++) f[v[0][i]] = true;
    for(int i = 0; i < m; i++) {
        if(!f[i]) v[0][b[0]++] = i;
    }

    fill(f, f + m, false);
    for(int i = 0; i < b[n - 1]; i++) f[v[n - 1][i]] = true;
    for(int i = 0; i < m; i++) {
        if(!f[i]) v[n - 1][b[n - 1]++] = i;
    }

    bool equal = true;
    for(int i = 0; i < m && equal; i++) {
        if(v[0][i] != v[n - 1][i]) equal = false;
    }

    if(equal) cout << "Yes" << '\n';
    else cout << "No" << '\n';

    return 0;
}
