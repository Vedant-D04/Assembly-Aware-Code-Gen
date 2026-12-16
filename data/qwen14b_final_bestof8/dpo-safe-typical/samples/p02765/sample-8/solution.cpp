#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
  ll N, R;
  cin >> N >> R;

  if(N < 10){
    R += 100 * (10 - N);
  }
  cout << R << '\n';

  return 0;
}
