#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n), c(n);
    for (int i = 0; i < n; ++i) cin >> v[i];
    for (int i = 0; i < n; ++i) cin >> c[i];

    int max_diff = INT_MIN;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int sum_v = 0, sum_c = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                sum_v += v[i];
                sum_c += c[i];
            }
        }
        max_diff = max(max_diff, sum_v - sum_c);
    }

    cout << max_diff << endl;
    return 0;
}
