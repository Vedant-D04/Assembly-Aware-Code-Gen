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

bool comp(const string& a, const string& b, int k) {
    if (b.size() == k) return a.size() > k;
    if (a.size() == k) return false;

    bool aIsDigit = '0' <= a[k] && a[k] <= '9';
    bool bIsDigit = '0' <= b[k] && b[k] <= '9';

    if (aIsDigit && bIsDigit) {
        int na = 0, nb = 0;
        int j = k;
        for (; j < a.size() && '0' <= a[j] && a[j] <= '9'; ++j)
            na = na * 10 + (a[j] - '0');
        for (; j < b.size() && '0' <= b[j] && b[j] <= '9'; ++j)
            nb = nb * 10 + (b[j] - '0');
        if (na != nb) return na > nb;
    } else if (aIsDigit) return true;
    else if (bIsDigit) return false;
    else if (a[k] != b[k]) return a[k] > b[k];
    return comp(a, b, j);
}

int main(){
    cin.tie(0); cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    for_(i, 0, n + 1) cin >> s[i];

    for_(i, 0, n) cout << (comp(s[0], s[i + 1], 0) ? '-' : '+') << '\n';

    return 0;
}
