#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t N;
  cin >> N;
  int X;
  cin >> X;

  vector<int> needs(N);
  for (auto &e : needs)
    cin >> e;

  int total_min_needs = accumulate(needs.begin(), needs.end(), 0);
  int remaining = X - total_min_needs;
  int max_doughnuts = N + remaining / *min_element(needs.begin(), needs.end());

  cout << max_doughnuts << '\n';

  return 0;
}
