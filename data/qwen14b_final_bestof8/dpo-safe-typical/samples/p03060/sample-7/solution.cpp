#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const double EPS = 1e-9;
typedef vector<int> vint;
typedef pair<int, int> pint;
#define rep(i, n) for(int i = 0; i < n; i++)
#define ALL(v) v.begin(), v.end()
#define MSG(a) cout << #a << " " << a << '\n';
template<class T, class C> void chmax(T& a, C b){ a = max(a, b); }
template<class T, class C> void chmin(T& a, C b){ a = min(a, b); }
int main(int argc, char* argv[]) {
    int n;
    vector<int> v(20);
    vector<int> c(20);

    cin >> n;
    rep(i, n) {
        cin >> v[i];
    }
    rep(i, n) {
        cin >> c[i];
    }
    int ans = 0;
    rep(i, n) {
        if (v[i] > c[i]) {
            ans += v[i] - c[i];
        }
    }
    cout << ans << '\n';

    return 0;
}
