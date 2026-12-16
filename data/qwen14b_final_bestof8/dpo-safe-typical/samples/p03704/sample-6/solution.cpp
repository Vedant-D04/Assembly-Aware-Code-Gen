#include<bits/stdc++.h>
using namespace std;

typedef long long ll;

ll num[19], cnt[19], bnt[19];

ll func(ll x) {
    if (x < 0) return x % 10 + 10;
    else return x % 10;
}

ll work(ll delta, int i) {
    if (i < 0) return delta == 0;
    if (i == 0) return 10 * (delta == 0);
    if (delta % 10 == 0) return cnt[9] * work(delta / 10, i - 2);
    else {
        ll tmp = 10 - func(delta);
        ll ans = 0;
        ans += cnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
        ans += cnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        return ans;
    }
}

int main() {
    ll delta; cin >> delta;
    ll ans = 0;
    for (int i = 1; i <= 18; i++) num[i] = num[i - 1] * 10 + 9;
    for (int i = 0; i <= 9; i++) for (int j = 0; j <= 9; j++) cnt[i - j + 9]++;
    for (int i = 0; i <= 9; i++) for (int j = 1; j <= 9; j++) bnt[i - j + 9]++;
    for (int i = 1; i <= 18; i++) {
        if (delta % 10 == 0) ans += bnt[9] * work(delta / 10, i - 2);
        else {
            ll tmp = 10 - func(delta);
            ans += bnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
            ans += bnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        }
    }
    cout << ans << '\n';
    return 0;
}
