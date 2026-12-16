#include <bits/stdc++.h>
#define _GLIBCXX_DEBUG
#define rep(i,n) for(int i = 0; i < (int)(n); i++)
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define sz(x) (int)(x).size()
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
using namespace std;
using ll = long long;
using P = pair<int, int>;
using vi = vector<int>;
using vc = vector<char>;
using vb = vector<bool>;
using vs = vector<string>;
using vll = vector<long long>;
using vp = vector<pair<int, int>>;
using vvi = vector<vector<int>>;
using vvc = vector<vector<char>>;
using vvll = vector<vector<long long>>;
template<class T> inline bool chmax(T &a, T b) { if (a<b) {a=b; return 1;} return 0;}
template<class T> inline bool chmin(T &a, T b) { if (b<a) {a=b; return 1;} return 0;}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    string s;
    cin >> n >> s;
    
    // Try both possible starting assignments for the first two animals
    for (int si = 0; si < 2; ++si) {
        for (int ti = 0; ti < 2; ++ti) {
            vector<char> d(n);
            d[0] = 'S' + si;
            d[1] = 'S' + ti;
            
            bool valid = true;
            for (int i = 2; i < n; ++i) {
                char expected = (s[i-1] == 'o') ? (d[i-1] == d[i-2] ? 'S' : 'W') : (d[i-1] != d[i-2] ? 'S' : 'W');
                d[i] = expected;
                if (d[i] != ('S' + (i % 2))) {
                    valid = false;
                    break;
                }
            }
            
            // Check the last animal against the first two
            if (valid) {
                char expected = (s[n-1] == 'o') ? (d[n-1] == d[0] ? 'S' : 'W') : (d[n-1] != d[0] ? 'S' : 'W');
                if (d[n-1] == expected) {
                    for (const auto& c : d) {
                        cout << c;
                    }
                    cout << '\n';
                    return 0;
                }
            }
        }
    }
    
    cout << -1 << '\n';
}
