#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<int> needs(n);
  int total_needs = 0;

  for (auto &e : needs) {
    cin >> e;
    total_needs += e;
  }

  int source;
  cin >> source;

  const int remaining = source - total_needs;
  const int max_additional = remaining / *min_element(needs.begin(), needs.end());
  cout << n + max_additional << '\n';

  return 0;
}
