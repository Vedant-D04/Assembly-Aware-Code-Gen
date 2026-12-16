#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  size_t N;
  int X;
  cin >> N >> X;

  vector<int> needs(N);
  int total_min = INT_MAX;
  int total_sum = 0;

  for (size_t i = 0; i < N; ++i) {
    cin >> needs[i];
    total_sum += needs[i];
    if (needs[i] < total_min) {
      total_min = needs[i];
    }
  }

  int remaining = X - total_sum;
  int additional_doughnuts = remaining / total_min;
  cout << N + additional_doughnuts << '\n';

  return 0;
}
