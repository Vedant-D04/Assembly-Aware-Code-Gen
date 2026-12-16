#include <bits/stdc++.h>
#define rep(i,n) for (int i = 0; i < (int)(n); i++)
#define REP(i,n) for (int i = 1; i < (int)(n); i++)
#define all(x) x.begin(),x.end()
#define rall(x) x.rbegin(),x.rend()
#define vout(x) rep(i,x.size()) cout << x[i] << " "
template<class T> bool chmin(T &a, T b) {if(a>b) {a=b;return 1;}return 0;}
template<class T> bool chmax(T &a, T b) {if(a<b) {a=b;return 1;}return 0;}
using namespace std;
using vint = vector<int>;
using vvint = vector<vector<int>>;
using ll = long long;
using vll = vector<ll>;
using vvll = vector<vector<ll>>;
using P = pair<int,int>;
const int inf = 1e9;
const ll inf_l = 1e18;
const int MAX = 1e5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k; cin >> n >> k;
    vint a(n);
    rep(i,n) cin >> a[i];
    
    // Pre-calculate prefix sums with modulo operation
    vll s(n + 1, 0);
    ll sum = 0;
    rep(i, n) {
        sum += a[i];
        s[i + 1] = (sum - (i + 1)) % k;
        if (s[i + 1] < 0) s[i + 1] += k; // Ensure non-negative remainder
    }

    // Count occurrences of each remainder
    unordered_map<int, int> mp;
    ll ans = 0;
    rep(i, n + 1) {
        if (i >= k) mp[s[i - k]]--;
        ans += mp[s[i]];
        mp[s[i]]++;
    }

    cout << ans << '\n';
}
