#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<int> aa(q);
    for(int i = 0; i < q; i++) {
        cin >> aa[i];
        aa[i]--;
    }

    vector<int> b(m, 0);
    vector<int> d(m, -1);
    vector<int> e(m, -1);
    int c = 0;

    for(int i = q - 1; i >= 0; i--) {
        int a = aa[i];
        if(d[a] == -1) {
            d[a] = c;
            e[c] = a;
            c++;
        }
        if(b[a] < n) {
            if(d[a] == 0 || b[a] < b[e[d[a] - 1]]) {
                b[a]++;
            }
        }
    }

    vector<bool> f(m, false);
    for(int i = 0; i < m; i++) {
        if(b[i] > 0) f[i] = true;
    }

    for(int i = 0; i < m; i++) {
        if(!f[i]) f[i] = true;
    }

    for(int i = 0; i < m; i++) {
        if(!f[i]) f[i] = true;
    }

    if(f[0] && f[m-1]) cout << "Yes" << '\n';
    else cout << "No" << '\n';

    return 0;
}
