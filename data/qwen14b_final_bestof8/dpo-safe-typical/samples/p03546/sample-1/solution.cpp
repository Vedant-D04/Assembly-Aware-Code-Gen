#include <bits/stdc++.h>
#define ALL(a)  (a).begin(),(a).end()
#define rep(i,n) for(int (i)=0;(i)<(n);(i)++)
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
typedef pair<long long, long long> Pll;
typedef vector<int> vi;
typedef vector<vector<int>> vvi;
typedef vector<long long> vll;
typedef vector<vector<long long>> vvll;
template <typename T> inline bool chmax(T& a, T b) { if (a < b) { a = b; return 1; } return 0; }
template <typename T> inline bool chmin(T& a, T b) { if (a > b) { a = b; return 1; } return 0; }
const long long INF = 1LL << 60;
const int INT_INF = 1 << 30;

int main(){
  int H, W;
  cin >> H >> W;
  vvi dp(10, vi(10, INT_INF));
  for(int i = 0; i < 10; i++){
    for(int j = 0; j < 10; j++){
     cin >> dp.at(i).at(j);
    }
  }
  vi counter(10, 0);
  for(int i = 0; i < H; i++){
    for(int j = 0; j < W; j++){
      int A;
      cin >> A;
      if(A != -1) counter.at(A)++;
    }
  }

  // Unroll the inner loop of the Floyd-Warshall algorithm
  for(int k = 0; k < 10; k++){
    for(int i = 0; i < 10; i++){
      for(int j = 0; j < 10; j += 2){
        int new_val = dp[i][k] + dp[k][j];
        if(new_val < dp[i][j]) dp[i][j] = new_val;
        if(j + 1 < 10){
          new_val = dp[i][k] + dp[k][j+1];
          if(new_val < dp[i][j+1]) dp[i][j+1] = new_val;
        }
      }
    }
  }

  int result = 0;
  for(int i = 0; i < 10; i++){
    result += dp.at(i).at(1) * counter.at(i);
  }
  cout << result << '\n';
}
