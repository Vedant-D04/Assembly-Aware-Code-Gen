#include <bits/stdc++.h>
#define INF 1e9
#define N 100000
using namespace std;

int main(){
  int n, m, hp[101];
  while(cin >> n && n){
    for(int i = 0; i < n; i++) cin >> hp[i];
    
    int dp[2][N+10] = {};
    for(int i = 0; i < 2; i++) for(int j = 1; j < N+10; j++) dp[i][j] = INF;
    
    vector<pair<int, int>> mg[2];  
    cin >> m;
    for(int i = 0, cost, dam; i < m; i++){
      string name, type;
      cin >> name >> cost >> type >> dam;
      if(dam) mg[type == "All"].emplace_back(dam, cost);
    }
    
    for(int k = 0; k < 2; k++){
      for(auto &[damage, cost] : mg[k]){
        for(int j = damage; j <= N; j += damage){
          dp[k][j] = min(dp[k][j], dp[k][j-damage] + cost);
        }
      }
    }
    
    for(int i = 0; i < 2; i++){
      for(int j = N; j >= 0; j--){
        dp[i][j] = min(dp[i][j], dp[i][j+1]);
      }
    }
    
    long long ans = INF;
    for(int i = 0; i <= N; i++){
      long long cost = dp[1][i];
      for(int j = 0; j < n; j++){
        cost += dp[0][max(0, hp[j] - i)];
      }
      ans = min(ans, cost);
    }
    
    cout << ans << '\n';
  }
  return 0;
}
