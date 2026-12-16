#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, k;
    cin >> n >> k;

    vector<ll> a(n);
    for(auto &x: a) cin >> x;

    // Use a prefix sum array to keep track of cumulative sums modulo k
    vector<ll> prefix_mod(n + 1, 0);
    for(ll i = 0; i < n; ++i)
        prefix_mod[i + 1] = (prefix_mod[i] + a[i]) % k;

    // Use a hashmap to count occurrences of each prefix sum modulo k
    unordered_map<ll, ll> count;
    ll result = 0;

    for(ll i = 0; i <= n; ++i) {
        ll target = (prefix_mod[i] - i + k) % k; // Calculate the required prefix sum modulo k
        if(count.find(target) != count.end())
            result += count[target];
        count[prefix_mod[i]]++;
    }

    cout << result << "\n";
    return 0;
}
