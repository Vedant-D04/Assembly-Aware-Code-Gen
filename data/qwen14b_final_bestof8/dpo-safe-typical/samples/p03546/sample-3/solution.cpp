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

// Function to compute the Floyd-Warshall algorithm efficiently
void floydWarshall(vvi &dp, int n) {
  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
      }
    }
  }
}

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

  // Compute the shortest path matrix using Floyd-Warshall
  floydWarshall(dp, 10);

  int result = 0;
  for(int i = 0; i < 10; i++){
    result += dp.at(i).at(1) * counter.at(i);
  }
  cout << result << '\n';
}
