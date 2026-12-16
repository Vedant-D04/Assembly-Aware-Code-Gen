#include <bits/stdc++.h>

using namespace std;

#define rep(i, n) for(int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    rep(i, n) cin >> a[i];
    
    int m;
    cin >> m;
    vector<int> b(m);
    rep(i, m) cin >> b[i];
    
    vector<int> res;
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            res.push_back(a[i]);
            i++;
        } else if (a[i] > b[j]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    while (i < n) {
        res.push_back(a[i]);
        i++;
    }
    
    for (int x : res) cout << x << '\n';
    
    return 0;
}
