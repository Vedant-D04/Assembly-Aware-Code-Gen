#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  string s, t;
  cin >> s >> t;

  // Check if all characters in t are present in s
  set<char> q(s.begin(), s.end());
  for (auto x : t) {
    if (!q.count(x)) {
      cout << -1 << '\n';
      return 0;
    }
  }

  const int n = s.size();
  s += s;  // Concatenate s with itself

  // Precompute the next occurrence of each character in s
  vector<array<int, 26>> d(s.size());
  array<int, 26> a;
  for (int i = 0; i < 26; ++i) a[i] = s.size();
  for (int i = int(s.size()) - 1; i >= 0; --i) {
    a[s[i] - 'a'] = i;
    d[i] = a;
  }

  int64_t ans = 0;
  int pos = 0;
  for (char c : t) {
    int idx = c - 'a';
    pos = d[pos][idx] + 1;
    if (pos >= n) pos -= n, ans += n;
  }
  cout << ans + pos << '\n';

  return 0;
}
