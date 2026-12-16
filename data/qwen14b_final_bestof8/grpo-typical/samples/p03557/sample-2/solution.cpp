#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<array<int, 3>> parts(n);
    long long ret = 0;

    for (int i = 0; i < n; ++i) {
        cin >> parts[i][0] >> parts[i][1] >> parts[i][2];
    }

    // Sort each category separately
    sort(parts.begin(), parts.end(), [](const array<int, 3>& a, const array<int, 3>& b) {
        return a[0] < b[0];
    });
    sort(parts.begin(), parts.end(), [](const array<int, 3>& a, const array<int, 3>& b) {
        return a[1] < b[1];
    });
    sort(parts.begin(), parts.end(), [](const array<int, 3>& a, const array<int, 3>& b) {
        return a[2] < b[2];
    });

    for (int i = 0; i < n; ++i) {
        auto pos1 = lower_bound(parts.begin(), parts.end(), parts[i][1], [](const array<int, 3>& a, int val) {
            return a[0] < val;
        }) - parts.begin();
        auto pos2 = upper_bound(parts.begin(), parts.end(), parts[i][1], [](int val, const array<int, 3>& a) {
            return val < a[2];
        }) - parts.begin();
        ret += (pos1 * (n - pos2));
    }

    cout << ret << '\n';
    return 0;
}
