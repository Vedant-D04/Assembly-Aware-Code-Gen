#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    cin >> m;
    vector<int> b(m);
    for(int i = 0; i < m; ++i) {
        cin >> b[i];
    }

    int i = 0, j = 0;
    while(i < n && j < m) {
        if(a[i] < b[j]) {
            cout << a[i] << '\n';
            ++i;
        } else if(a[i] > b[j]) {
            ++j;
        } else {
            ++i;
            ++j;
        }
    }
    while(i < n) {
        cout << a[i] << '\n';
        ++i;
    }

    return 0;
}
