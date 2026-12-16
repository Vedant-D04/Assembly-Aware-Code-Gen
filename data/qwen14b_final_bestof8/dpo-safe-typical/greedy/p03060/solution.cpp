#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int v[20], c[20];
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }

    int ans = 0;
    for (int i = 0; i < n; i += 4) {
        if (i + 3 < n) {
            ans += max(0, v[i] - c[i]) + max(0, v[i+1] - c[i+1]) + max(0, v[i+2] - c[i+2]) + max(0, v[i+3] - c[i+3]);
        } else if (i + 2 < n) {
            ans += max(0, v[i] - c[i]) + max(0, v[i+1] - c[i+1]) + max(0, v[i+2] - c[i+2]);
        } else if (i + 1 < n) {
            ans += max(0, v[i] - c[i]) + max(0, v[i+1] - c[i+1]);
        } else {
            ans += max(0, v[i] - c[i]);
        }
    }

    cout << ans << '\n';
    return 0;
}
