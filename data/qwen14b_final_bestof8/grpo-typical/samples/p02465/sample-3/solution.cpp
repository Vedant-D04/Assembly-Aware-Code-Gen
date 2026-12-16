#include <bits/stdc++.h>

using namespace std;

#define rep(i, n) for(int i = 0; i < (int)(n); i++)

using vint = vector<int>;

int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int n;
    cin >> n;
    vint a(n);
    rep(i, n) cin >> a[i];
    int m;
    cin >> m;
    vint b(m);
    rep(i, m) cin >> b[i];

    int i = 0, j = 0;
    while (i < n && j < m) {
        if (a[i] < b[j]) {
            cout << a[i] << '\n';
            i++;
        } else if (a[i] > b[j]) {
            j++;
        } else {
            i++;
            j++;
        }
    }
    while (i < n) {
        cout << a[i] << '\n';
        i++;
    }

    return 0;
}
