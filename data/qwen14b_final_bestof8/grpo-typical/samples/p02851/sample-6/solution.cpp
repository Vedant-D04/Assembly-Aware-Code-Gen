#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<long long> s(n + 1, 0);
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        s[i + 1] = (sum - i) % k;
    }

    unordered_map<int, int> mp;
    long long ans = 0;
    for (int i = 0; i <= n; ++i) {
        if (i >= k) {
            mp[s[i - k]]--;
        }
        ans += mp[s[i]];
        mp[s[i]]++;
    }

    cout << ans << '\n';
    return 0;
}
