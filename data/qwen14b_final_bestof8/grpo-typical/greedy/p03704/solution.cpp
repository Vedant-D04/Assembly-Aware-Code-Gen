#include <bits/stdc++.h>
using namespace std;

#define MAXN 55

template <typename T> void read(T &x) {
    x = 0; int f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = x * 10 + c - '0';
    x *= f;
}

long long bnt[MAXN], cnt[MAXN];
long long num[MAXN];

long long func(long long x) {
    if (x < 0) return x % 10 + 10;
    else return x % 10;
}

long long work(long long delta, int i) {
    if (i < 0) return delta == 0;
    if (i == 0) return 10 * (delta == 0);
    if (delta % 10 == 0) return cnt[9] * work(delta / 10, i - 2);
    else {
        long long tmp = 10 - func(delta), ans = 0;
        ans += cnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
        ans += cnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        return ans;
    }
}

int main() {
    long long delta; read(delta);
    long long ans = 0;
    for (int i = 1; i <= 18; i++)
        num[i] = num[i - 1] * 10 + 9;
    for (int i = 0; i <= 9; i++)
        for (int j = 0; j <= 9; j++)
            cnt[i - j + 9]++;
    for (int i = 0; i <= 9; i++)
        for (int j = 1; j <= 9; j++)
            bnt[i - j + 9]++;
    for (int i = 1; i <= 18; i++) {
        if (delta % 10 == 0) ans += bnt[9] * work(delta / 10, i - 2);
        else {
            long long tmp = 10 - func(delta);
            ans += bnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
            ans += bnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        }
    }
    cout << ans << '\n';
    return 0;
}
