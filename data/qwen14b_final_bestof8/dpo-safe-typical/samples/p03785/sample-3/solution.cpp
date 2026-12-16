#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
using vi = vector<int>;
using vl = vector<long long>;
using pii = pair<int, int>;
using pll = pair<long long, long long>;

template<class T> bool chmax(T &a, const T &b) { if (a < b) { a = b; return 1; } return 0; }
template<class T> bool chmin(T &a, const T &b) { if (b < a) { a = b; return 1; } return 0; }

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, C, K;
    cin >> N >> C >> K;
    vi T(N);
    for (auto &t : T) cin >> t;
    sort(begin(T), end(T));

    int ans = 0;
    for (int i = 0, j = 0; i < N; ++j) {
        int cnt = 0;
        while (i < N && T[i] <= T[j] + K && cnt < C) {
            ++i;
            ++cnt;
        }
        ++ans;
    }

    cout << ans << '\n';
    return 0;
}
