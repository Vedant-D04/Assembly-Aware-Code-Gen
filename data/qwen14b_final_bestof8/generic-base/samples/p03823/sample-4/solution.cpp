#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;

    vector<long long> S(N);
    for (auto &s : S) cin >> s;

    long long ans = 0;
    long long last = -B - 1;
    long long x = 1, y = 1;

    for (long long i = 0; i < N; ++i) {
        long long cur = S[i];
        
        if (cur - last >= A) {
            x = (x * 2) % MOD;
        }
        if (cur - last >= B) {
            y = (y * 2) % MOD;
        }
        
        ans = (ans + (x - y + MOD) % MOD) % MOD;
        last = cur;
    }

    cout << ans << endl;

    return 0;
}
