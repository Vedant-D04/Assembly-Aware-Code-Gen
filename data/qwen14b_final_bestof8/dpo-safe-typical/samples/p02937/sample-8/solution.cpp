#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  string s, t;
  cin >> s >> t;

  // Check if all characters in t are in s
  set<char> q(s.begin(), s.end());
  for (auto x : t) {
    if (!q.count(x)) {
      cout << -1 << '\n';
      return 0;
    }
  }

  const int n = s.size();
  int pos = 0;
  int64_t ans = 0;

  // Precompute positions for each character in s
  vector<vector<int>> positions(26);
  for (int i = 0; i < n; ++i) {
    positions[s[i] - 'a'].push_back(i);
  }

  // Find the minimum i such that t is a subsequence of s repeated i times
  for (char c : t) {
    int idx = c - 'a';
    auto& p = positions[idx];
    auto it = lower_bound(p.begin(), p.end(), pos);
    if (it == p.end()) {
      pos = *p.begin() + 1;
      ++ans;
    } else {
      pos = *it + 1;
    }
  }

  cout << ans * n + pos << '\n';

  return 0;
}
