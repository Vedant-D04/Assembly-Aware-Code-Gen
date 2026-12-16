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
int len[1003];

bool comp(string& a, string& b, int ka, int kb) { // a > b
    while (ka < len[a] && kb < len[b]) {
        if ('0' <= b[kb] && b[kb] <= '9') {
            if ('0' <= a[ka] && a[ka] <= '9') {
                int na = 0, nb = 0;
                while (ka < len[a] && '0' <= a[ka] && a[ka] <= '9')
                    na = na * 10 + (a[ka++] - '0');
                while (kb < len[b] && '0' <= b[kb] && b[kb] <= '9')
                    nb = nb * 10 + (b[kb++] - '0');
                if (na > nb) return true;
                else if (na < nb) return false;
            } else return true;
        } else if ('0' <= a[ka] && a[ka] <= '9') return false;
        else {
            if (a[ka] > b[kb]) return true;
            else if (a[ka] < b[kb]) return false;
            ka++;
            kb++;
        }
    }
    return (kb == len[b]) && (ka != len[a]);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    rep(i, n + 1) {
        cin >> s[i];
        len[i] = s[i].size();
    }

    rep(i, n) cout << (comp(s[0], s[i+1], 0, 0) ? '-' : '+') << '\n';

    return 0;
}
