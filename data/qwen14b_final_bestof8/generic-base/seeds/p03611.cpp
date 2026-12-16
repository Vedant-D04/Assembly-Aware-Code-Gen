#include <bits/stdc++.h>
using namespace std;
const int INF = 1001001001;

int main() {
int N;
cin >> N;
vector<int> vec(N),a(100000);
int maxi = 0;
for (int i = 0;i < N;i++) {
  cin >> vec.at(i);
  if (vec.at(i) > maxi) maxi = vec.at(i);
  a.at(vec.at(i))++;
}

int ans = a.at(0) + a.at(1);
for (int i = 1;i < maxi;i++) {
  int cnt = 0;
  cnt = a.at(i-1) + a.at(i) + a.at(i+1);
  if (ans < cnt) ans = cnt;
}

cout << ans << '\n';

return 0;
}