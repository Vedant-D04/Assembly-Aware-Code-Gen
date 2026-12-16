#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
  ll N, R;
  cin >> N >> R;

  ll adjustment = max(0LL, (10 - N) * 100);
  ll inner_rating = R + adjustment;

  cout << inner_rating << '\n';
}
