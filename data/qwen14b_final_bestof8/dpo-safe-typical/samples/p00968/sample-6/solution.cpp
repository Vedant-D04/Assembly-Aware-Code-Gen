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

inline bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

inline bool is_letter(char c) {
    return ('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z');
}

inline int parse_number(const string &str, int &start) {
    int num = 0;
    while (is_digit(str[start])) {
        num = num * 10 + (str[start++] - '0');
    }
    return num;
}

bool comp(const string &a, const string &b, int k) { // a > b
    if (b.length() == k) {
        return a.length() > k;
    } else if (a.length() == k) {
        return false;
    }

    char ca = a[k], cb = b[k];
    
    if (is_digit(cb)) {
        if (is_digit(ca)) {
            int na = parse_number(a, k);
            int nb = parse_number(b, k);
            if (na > nb) return true;
            if (na < nb) return false;
            return comp(a, b, k);
        } else {
            return true;
        }
    } else if (is_digit(ca)) {
        return false;
    } else {
        if (ca > cb) return true;
        if (ca < cb) return false;
    }
    return comp(a, b, k + 1);
}

int main(){
    cin.tie(0);cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    rep(i, n+1)cin >> s[i];

    rep(i, n)cout << ( comp(s[0], s[i+1], 0) ? '-' : '+' ) << '\n';

	return 0;
}
