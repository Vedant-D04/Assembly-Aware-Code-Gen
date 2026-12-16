#include <bits/stdc++.h>
using namespace std;

template <typename T> void read(T &x) {
    x = 0; int f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = x * 10 + c - '0';
    x *= f;
}

const int MAXN = 55;
long long num[MAXN], cnt[19], bnt[19];

int main() {
    long long D; read(D);
    long long ans = 0;

    // Precompute powers of 10
    num[0] = 1;
    for (int i = 1; i <= 18; ++i)
        num[i] = num[i - 1] * 10;

    // Precompute counts
    for (int i = 0; i <= 9; ++i)
        for (int j = 0; j <= 9; ++j)
            cnt[i - j + 9]++;

    for (int i = 0; i <= 9; ++i)
        for (int j = 1; j <= 9; ++j)
            bnt[i - j + 9]++;

    for (int i = 1; i <= 18; ++i) {
        long long delta = D;
        if (delta % 10 == 0) {
            ans += bnt[9] * cnt[9];
        } else {
            long long tmp = 10 - delta % 10;
            ans += bnt[tmp + 9] * cnt[(delta - tmp * num[i]) / 10];
            ans += bnt[tmp - 1] * cnt[(delta - (tmp - 10) * num[i]) / 10];
        }
    }

    cout << ans << '\n';
    return 0;
}
