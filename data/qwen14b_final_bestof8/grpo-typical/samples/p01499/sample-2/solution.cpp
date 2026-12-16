#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long int lli;
const lli mod = 1e9 + 7;

int main() {
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> s[i];
    }
    sort(s.begin(), s.end());

    vector<lli> prefix_sum(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        auto it = lower_bound(s.begin(), s.begin() + i, s[i] - t);
        prefix_sum[i + 1] = (prefix_sum[i] + (i - (it - s.begin()) + 1)) % mod;
    }

    lli ans = 1;
    for (int i = 1; i <= n; ++i) {
        ans = (ans * prefix_sum[i]) % mod;
    }
    cout << ans << '\n';
    return 0;
}
