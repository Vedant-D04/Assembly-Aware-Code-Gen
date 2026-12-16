#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    
    int a[q];
    for(int i = 0; i < q; i++) {
        cin >> a[i];
        a[i]--;
    }
    
    int b[m] = {0};
    int d[m] = {0};
    int e[m] = {0};
    int c = 0;
    
    vector<vector<int>> v(n);
    
    for(int i = q - 1; i >= 0; i--) {
        int ai = a[i];
        if(b[ai] == 0) {
            d[ai] = c;
            e[c] = ai;
            c++;
        }
        if(b[ai] < n) {
            if(d[ai] == 0 || b[ai] < b[e[d[ai] - 1]]) {
                v[b[ai]].push_back(ai);
                b[ai]++;
            }
        }
    }
    
    bool f[m] = {false};
    for(int x : v[0]) f[x] = true;
    for(int i = 0; i < m; i++) {
        if(!f[i]) v[0].push_back(i);
    }
    
    fill(f, f + m, false);
    for(int x : v[n - 1]) f[x] = true;
    for(int i = 0; i < m; i++) {
        if(!f[i]) v[n - 1].push_back(i);
    }
    
    if(v[0] == v[n - 1]) cout << "Yes" << '\n';
    else cout << "No" << '\n';
}
