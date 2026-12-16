#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k; cin >> n >> k;
    vector<long long> a(n);
    for(auto& x : a) cin >> x;

    long long sum = 0;
    long long ans = 0;
    vector<long long> mp(k, 0);
    mp[0] = 1; // Base case for empty subsequence

    for(int i = 0; i < n; ++i) {
        sum += a[i];
        long long rem = (sum - (i + 1)) % k;
        if(rem < 0) rem += k;
        ans += mp[rem];
        mp[rem]++;
    }

    cout << ans << '\n';
}
