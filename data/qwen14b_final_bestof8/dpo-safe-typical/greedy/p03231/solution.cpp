#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    int l = n / __gcd(n, m) * m;
    int g = __gcd(n, m);
    bool j = true;
    for (int i = 0; i < g; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            j = false;
            break;
        }
    }
    if (j) cout << l << '\n';
    else cout << -1 << '\n';
}
