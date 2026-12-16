#include <bits/stdc++.h>

using namespace std;

typedef uint32_t ui;

#define vi vector<ui>
#define rep(i,n) for(ui i=0;i<(n);i++)
#define rep1(i,n) for(ui i=1;i<=(n);i++)

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  ui n, e, t;
  cin >> n >> e >> t;
  vi x(n + 1);
  rep1 (i, n) cin >> x[i];

  vi dp(n + 1, 1000000001u);
  dp[0] = 0;

  rep1 (i, n) {
    rep(j, i) {
      if (2 * (x[i] - x[j]) >= t) {
        dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
      } else {
        dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
        break;
      }
    }
  }
  cout << dp[n] + e - x[n] << '\n';
}
