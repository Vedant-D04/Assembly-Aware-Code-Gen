#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=a; i< (int)(b); ++i)
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
typedef long double ld;
using ll=long long;
using namespace std;
const int mod=1e9+7;
const ll inf = 1LL << 60;
const ld pi = (acos(-1));
template<class T>bool chmax(T &a, const T &b) { if (a<b) { a=b; return 1; } return 0; }
template<class T>bool chmin(T &a, const T &b) { if (b<a) { a=b; return 1; } return 0; }

vector<pair<ll,ll>> prime(ll n){
    vector<pair<ll,ll>> res;
    if (n % 2 == 0) {
        int num = 0;
        while (n % 2 == 0) { ++num; n /= 2; }
        res.push_back(make_pair(2, num));
    }
    for(ll p=3; p*p <= n; p+=2){
        if(n%p!=0) continue;
        int num=0;
        while(n%p==0){ ++num; n/=p;}
        res.push_back(make_pair(p,num));
    }
    if(n!=1) res.push_back(make_pair(n,1));
    return res;
}

int main(){
  cin.tie(0);
  ios::sync_with_stdio(false);
  cout << fixed << setprecision(20);
  
  ll a,b; cin >> a >> b;
  ll g = __gcd(a,b);
  auto p = prime(g);
  cout << p.size() + 1 << '\n';
  
}
