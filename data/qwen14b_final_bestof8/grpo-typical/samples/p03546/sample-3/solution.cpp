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

inline void update_min(int& a, int b) {
    if (a > b) a = b;
}

int main(){
  int H, W;
  cin >> H >> W;
  array<array<int, 10>, 10> dp = {};
  for(int i = 0; i < 10; i++){
    for(int j = 0; j < 10; j++){
      cin >> dp[i][j];
    }
  }
  array<int, 10> counter = {};
  for(int i = 0; i < H; i++){
    for(int j = 0; j < W; j++){
      int A;
      cin >> A;
      if(A != -1) counter[A]++;
    }
  }

  for(int k = 0; k < 10; k++){
    for(int i = 0; i < 10; i+=2){
      for(int j = 0; j < 10; j+=2){
        update_min(dp[i][j], dp[i][k] + dp[k][j]);
        update_min(dp[i][j+1], dp[i][k] + dp[k][j+1]);
        update_min(dp[i+1][j], dp[i+1][k] + dp[k][j]);
        update_min(dp[i+1][j+1], dp[i+1][k] + dp[k][j+1]);
      }
    }
  }

  int result = 0;
  for(int i = 0; i < 10; i++){
    result += dp[i][1] * counter[i];
  }
  cout << result << '\n';
}
