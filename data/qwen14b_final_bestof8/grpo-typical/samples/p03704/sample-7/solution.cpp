#include <bits/stdc++.h>
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = x * 10 + c - '0';
    x *= f;
}

constexpr int MAXN = 55;
long long bnt[MAXN], cnt[MAXN];
long long num[MAXN];

inline long long func(long long x) {
    return x < 0 ? x % 10 + 10 : x % 10;
}

long long work(long long delta, int i) {
    if (i < 0) return delta == 0;
    if (i == 0) return 10 * (delta == 0);
    if (delta % 10 == 0) return cnt[9] * work(delta / 10, i - 2);
    else {
        long long tmp = 10 - func(delta);
        return cnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2) +
               cnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
    }
}

int main() {
    long long delta; read(delta);
    long long ans = 0;
    num[0] = 0;
    for (int i = 1; i <= 18; ++i)
        num[i] = num[i - 1] * 10 + 9;
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j)
            cnt[i - j + 9]++;
    for (int i = 0; i <= 9; ++i)
        for (int j = 1; j <= 9; ++j)
            bnt[i - j + 9]++;
    for (int i = 1; i <= 18; ++i) {
        if (delta % 10 == 0)
            ans += bnt[9] * work(delta / 10, i - 2);
        else {
            long long tmp = 10 - func(delta);
            ans += bnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
            ans += bnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        }
    }
    cout << ans << '\n';
    return 0;
}
