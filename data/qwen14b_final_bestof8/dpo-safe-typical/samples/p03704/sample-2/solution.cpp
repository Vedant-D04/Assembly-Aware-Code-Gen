#include <bits/stdc++.h>
using namespace std;

const int MAXN = 55;
long long cnt[20];

long long func(long long x) {
    if (x < 0) return x % 10 + 10;
    else return x % 10;
}

long long work(long long delta, int i) {
    if (i < 0) return delta == 0;
    if (i == 0) return 10 * (delta == 0);
    if (delta % 10 == 0) return cnt[9] * work(delta / 10, i - 2);
    else {
        long long tmp = 10 - func(delta);
        long long ans = 0;
        ans += cnt[tmp + 9] * work((delta - tmp * 9) / 10, i - 2);
        ans += cnt[tmp - 1] * work((delta - (tmp - 10) * 9) / 10, i - 2);
        return ans;
    }
}

int main() {
    long long delta;
    cin >> delta;
    long long ans = 0;
    for (int i = 0; i <= 9; i++)
        for (int j = 0; j <= 9; j++)
            cnt[i - j + 9]++;
    for (int i = 1; i <= 18; i++)
        if (delta % 10 == 0) ans += cnt[9] * work(delta / 10, i - 2);
        else {
            long long tmp = 10 - func(delta);
            ans += cnt[tmp + 9] * work((delta - tmp * 9) / 10, i - 2);
            ans += cnt[tmp - 1] * work((delta - (tmp - 10) * 9) / 10, i - 2);
        }
    cout << ans << '\n';
    return 0;
}
