#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long E, T;
    cin >> N >> E >> T;

    vector<long long> bears(N);
    for (auto &x : bears) cin >> x;

    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        long long wait_time = max(0LL, T - (ans - bears[i]));
        ans += bears[i] + wait_time + 1;
    }
    ans += E - bears.back();

    cout << ans << '\n';
    return 0;
}
