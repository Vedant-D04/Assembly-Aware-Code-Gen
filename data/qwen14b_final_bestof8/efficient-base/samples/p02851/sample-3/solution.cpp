#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll k;
    cin >> n >> k;

    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Precompute prefix sums modulo k
    vector<ll> prefix_sum_mod(n+1, 0);
    for(int i = 0; i < n; ++i){
        prefix_sum_mod[i+1] = (prefix_sum_mod[i] + a[i]) % k;
    }

    // Count occurrences of each prefix sum modulo k
    map<ll, int> count_map;
    for(int i = 0; i <= n; ++i){
        count_map[prefix_sum_mod[i]]++;
    }

    // Calculate the number of valid subsequences
    ll result = 0;
    for(int i = 0; i <= n; ++i){
        ll target = (prefix_sum_mod[i] - (i % k) + k) % k;
        result += count_map[target] - 1; // Subtract 1 to exclude the subsequence ending at i itself
    }

    cout << result << '\n';

    return 0;
}
