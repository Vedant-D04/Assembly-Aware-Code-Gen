#include <bits/stdc++.h>

using namespace std;

#define int long long
#define all(v) (v).begin(), (v).end()
#define rep(i, n) for(int i = 0; i < (int)(n); i++)

using vint = vector<int>;

signed main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int n;
    cin >> n;
    vint a(n);
    for(int i = 0; i < n; i++) cin >> a[i];
    int m;
    cin >> m;
    vint b(m);
    for(int i = 0; i < m; i++) cin >> b[i];

    vint res;
    int i = 0, j = 0;
    while(i < n && j < m) {
        if(a[i] < b[j]) {
            res.push_back(a[i]);
            i++;
        } else if(a[i] > b[j]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    while(i < n) {
        res.push_back(a[i]);
        i++;
    }

    for(int x : res) cout << x << '\n';

    return 0;
}
