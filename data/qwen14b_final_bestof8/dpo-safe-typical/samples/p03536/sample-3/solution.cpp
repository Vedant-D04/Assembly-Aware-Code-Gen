#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, a[5050], b[5050];
pair<int, int> p[5050];

int gcd(int x, int y) {
    while (y) {
        int temp = x % y;
        x = y;
        y = temp;
    }
    return x;
}

int lcm(int x, int y) {
    return x / gcd(x, y) * y;
}

int main() {
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        p[i] = {a[i] + b[i], i};
    }
    sort(p, p + n);
    
    int dp[5050] = {};
    int res = 0;
    for (int i = 0; i < n; ++i) {
        int id = p[i].second;
        for (int j = res; j >= 0; --j) {
            if (dp[j] <= a[id]) {
                dp[j + 1] = max(dp[j + 1], dp[j] + b[id]);
                res = max(res, j + 1);
            }
        }
    }
    cout << res << '\n';
}
