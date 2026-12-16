#include <bits/stdc++.h>
using namespace std;

void read(int &x) {
    x = 0; int f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = x * 10 + c - '0';
    x *= f;
}

const int MAXN = 55;
long long bnt[MAXN], cnt[MAXN];
long long num[MAXN];

int main() {
    int delta; read(delta);
    long long ans = 0;

    // Precompute num[i] = num[i-1] * 10 + 9
    num[0] = 9;
    for (int i = 1; i <= 18; i++) {
        num[i] = num[i - 1] * 10 + 9;
    }

    // Precompute cnt[i-j+9] and bnt[i-j+9]
    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j <= 9; j++) {
            cnt[i - j + 9]++;
            bnt[i - j + 9]++;
        }
    }

    // Main logic
    for (int i = 1; i <= 18; i++) {
        if (delta % 10 == 0) {
            ans += bnt[9] * work(delta / 10, i - 2);
        } else {
            int tmp = 10 - (delta % 10);
            ans += bnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
            ans += bnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        }
    }

    cout << ans << '\n';
    return 0;
}

// Function to perform the recursive calculation
long long work(long long delta, int i) {
    if (i < 0) return delta == 0;
    if (i == 0) return 10 * (delta == 0);
    if (delta % 10 == 0) return cnt[9] * work(delta / 10, i - 2);
    else {
        int tmp = 10 - (delta % 10);
        long long ans = 0;
        ans += cnt[tmp + 9] * work((delta - tmp * num[i]) / 10, i - 2);
        ans += cnt[tmp - 1] * work((delta - (tmp - 10) * num[i]) / 10, i - 2);
        return ans;
    }
}
