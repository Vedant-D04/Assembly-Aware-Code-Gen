#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll M;
    cin >> N >> M;
    vector<ll> A(N);
    for(auto& a : A) cin >> a;

    vector<ll> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i)
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % M;

    unordered_map<ll, int> count;
    count[0] = 1;
    ll result = 0;
    for(int i = 1; i <= N; ++i) {
        auto it = count.find(prefix_sum[i]);
        if(it != count.end())
            result += it->second;
        count[prefix_sum[i]]++;
    }

    cout << result << '\n';
    return 0;
}
