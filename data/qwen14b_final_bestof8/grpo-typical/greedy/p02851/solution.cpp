#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<long long> s(n + 1, 0);
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        s[i] = (sum - i) % k;
        sum += a[i];
    }
    s[n] = (sum - n) % k;

    vector<int> mp(k, 0);
    long long ans = 0;
    for (int i = 0; i <= n; ++i) {
        if (i >= k) {
            mp[s[i - k]]--;
        }
        ans += mp[s[i]];
        mp[s[i]]++;
    }

    cout << ans << '\n';
}
