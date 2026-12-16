#include <bits/stdc++.h>

using namespace std;

#define int long long
#define all(v) (v).begin(), (v).end()
#define rep(i, n) for(int i = 0; i < (int)(n); i++)

using vint = vector<int>;

int main() {
  cin.tie(0);
  ios_base::sync_with_stdio(0);
  
  int n;
  cin >> n;
  vint a(n);
  for(int i = 0; i < n; i++) cin >> a[i];
  
  int m;
  cin >> m;
  vint b(m);
  for(int i = 0; i < m; i++) cin >> b[i];
  
  vint res;
  set_difference(all(a), all(b), back_inserter(res));
  
  for(int x : res) cout << x << '\n';
  
  return 0;
}
