#include <bits/stdc++.h>

using namespace std;

using pii = pair<int, int>;
using ll = long long;

#define for_(i, a, b) for(int i = (a);i < (b);++i)
#define rfor_(i, a, b) for(int i = (b)-1;i >= (a);--i)
#define rep(i, n) for_(i, 0, n)
#define rrep(i, n) rfor_(i, 0, n)

#define pb push_back
#define mp make_pair
#define ft first
#define sd second

int n;
string s[1003];

bool comp(const string& a, const string& b) { // a > b
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (isdigit(a[i]) && isdigit(b[j])) {
            int na = 0, nb = 0;
            while (i < a.size() && isdigit(a[i])) {
                na = na * 10 + (a[i] - '0');
                ++i;
            }
            while (j < b.size() && isdigit(b[j])) {
                nb = nb * 10 + (b[j] - '0');
                ++j;
            }
            if (na > nb) return true;
            if (na < nb) return false;
        } else if (isdigit(a[i])) {
            return true;
        } else if (isdigit(b[j])) {
            return false;
        } else {
            if (a[i] > b[j]) return true;
            if (a[i] < b[j]) return false;
            ++i;
            ++j;
        }
    }
    return a.size() > b.size();
}

int main(){
    cin.tie(0); cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    rep(i, n+1) cin >> s[i];

    rep(i, n) cout << (comp(s[0], s[i+1]) ? '-' : '+') << '\n';

    return 0;
}
