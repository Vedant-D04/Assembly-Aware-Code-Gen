#include <bits/stdc++.h>
#include <unistd.h>
 
using namespace std;
 
#define DEBUG(x) cerr<<#x<<": "<<x<<endl;
#define DEBUG_VEC(v) cerr<<#v<<":";for(int i=0;i<v.size();i++) cerr<<" "<<v[i]; cerr<<endl
#define DEBUG_MAT(v) cerr<<#v<<endl;for(int i=0;i<v.size();i++){for(int j=0;j<v[i].size();j++) {cerr<<v[i][j]<<" ";}cerr<<endl;}
 
 
typedef long long ll;

#define vi vector<int>
#define vl vector<ll>
#define vii vector< vector<int> >
#define vll vector< vector<ll> >
#define vs vector<string>
#define pii pair<int,int>
#define pis pair<int,string>
#define psi pair<string,int>
#define pll pair<ll,ll>
template<class S, class T> pair<S, T> operator+(const pair<S, T> &s, const pair<S, T> &t) { return pair<S, T>(s.first + t.first, s.second + t.second); }
template<class S, class T> pair<S, T> operator-(const pair<S, T> &s, const pair<S, T> &t) { return pair<S, T>(s.first - t.first, s.second - t.second); }
template<class S, class T> ostream& operator<<(ostream& os, pair<S, T> p) { os << "(" << p.first << ", " << p.second << ")"; return os; }
#define X first
#define Y second
#define rep(i,n) for(int i=0;i<(n);i++)
#define rep1(i,n) for(int i=1;i<=(n);i++)
#define rrep(i,n) for(int i=(n)-1;i>=0;i--)
#define rrep1(i,n) for(int i=(n);i>0;i--)
#define REP(i,a,b) for(int i=a;i<b;i++)
#define in(x, a, b) (a <= x && x < b)
#define all(c) c.begin(),c.end()
template<class T> bool chmax(T &a, const T &b) { if (a<b) { a = b; return 1; } return 0; }
template<class T> bool chmin(T &a, const T &b) { if (a>b) { a = b; return 1; } return 0; }
#define UNIQUE(v) v.erase(std::unique(v.begin(), v.end()), v.end());
const ll inf = 1000000001;
const ll INF = (ll)1e18 + 1;
const ll MOD = 1000000007;
//const ll MOD = 998244353;
const double pi = 3.14159265358979323846;
#define Sp(p) cout<<setprecision(15)<< fixed<<p<< '\n';
int dx[4] = { -1,0, 1,0 }, dy[4] = { 0,1,0,-1 };
int dx2[8] = { 1,1,0,-1,-1,-1,0,1 }, dy2[8] = { 0,1,1,1,0,-1,-1,-1 };
#define fio() cin.tie(0); ios::sync_with_stdio(false);
// #define mp make_pair
//#define endl '\n'


int main() {
  int n, e, t;
  cin >> n >> e >> t;
  vl x(n + 1);
  rep1 (i, n) cin >> x[i];

  vl dp(n + 1, INF);

  set<pll> near, far;
  dp[0] = 0;
  near.insert(pll(0, 0));
  rep1 (i, n) {
    while (near.size() > 0) {
      auto itr = near.begin();
      ll val = itr->first, j = itr->second;
      if (2*(x[i] - x[j + 1]) >= t) {
        near.erase(near.begin());
        far.insert(pll(dp[j] - x[j] - 2*x[j + 1], j));
      }
      else {
        dp[i] = dp[j] - x[j] + x[i] + t;
        break;
      }
    }
    if (far.size() > 0) {
      auto itr = far.begin();
      ll val = itr->first, j = itr->second;
      chmin(dp[i], val + 3 * x[i]);
    }
    /*
    DEBUG("near");
    for (auto itr = near.begin(); itr != near.end(); itr++) DEBUG(*itr);
    DEBUG("far");
    for (auto itr = far.begin(); itr != far.end(); itr++) DEBUG(*itr);
    //*/
    near.insert(pll(dp[i] - x[i], i));
  }
  //DEBUG_VEC(dp);
  cout << dp[n] + e - x[n] << '\n';
}
