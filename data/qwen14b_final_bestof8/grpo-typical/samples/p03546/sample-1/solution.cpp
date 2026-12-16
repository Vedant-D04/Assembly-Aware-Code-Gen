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
  int dp[100]; // Flattened dp array
  for(int i = 0; i < 100; i++){
    cin >> dp[i];
  }
  int counter[10] = {0};
  for(int i = 0; i < H; i++){
    for(int j = 0; j < W; j++){
      int A;
      cin >> A;
      if(A != -1) counter[A]++;
    }
  }

  for(int k = 0; k < 10; k++){
    for(int i = 0; i < 10; i++){
      for(int j = 0; j < 10; j++){
        int index_ij = i * 10 + j;
        int index_ik = i * 10 + k;
        int index_kj = k * 10 + j;
        if(dp[index_ij] > dp[index_ik] + dp[index_kj]){
          dp[index_ij] = dp[index_ik] + dp[index_kj];
        }
      }
    }
  }

  int result = 0;
  for(int i = 0; i < 10; i++){
    result += dp[i * 10 + 1] * counter[i];
  }
  cout << result << '\n';
}
