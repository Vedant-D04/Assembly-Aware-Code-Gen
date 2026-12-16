#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s, t;
  cin >> s >> t;

  // Check if all characters in t are in s
  bool can_be_subsequence = true;
  for (char c : t) {
    if (s.find(c) == string::npos) {
      can_be_subsequence = false;
      break;
    }
  }

  if (!can_be_subsequence) {
    cout << -1 << '\n';
    return 0;
  }

  const int n = s.size();
  s += s;
  vector<vector<int>> d(n, vector<int>(26, -1));

  // Precompute the next occurrence of each character
  for (int i = n - 1; i >= 0; --i) {
    d[i] = d[i + 1];
    d[i][s[i] - 'a'] = i;
  }

  int64_t ans = 0;
  int pos = 0;

  // Find the minimum i such that t is a subsequence of s repeated i times
  for (char c : t) {
    pos = d[pos][c - 'a'];
    if (pos == -1) {
      cout << -1 << '\n';
      return 0;
    }
    pos++;
    if (pos >= n) {
      pos -= n;
      ans += n;
    }
  }

  cout << ans + pos << '\n';

  return 0;
}
