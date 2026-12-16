#include<bits/stdc++.h>
using namespace std;

void read(long long &x) {
    x = 0;
    char c = getchar();
    for (; c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        x = x * 10 + c - '0';
}

long long func(long long x) {
    return x % 10;
}

int main() {
    long long delta;
    read(delta);

    long long cnt[19] = {0};
    long long bnt[19] = {0};

    for (int i = 0; i <= 9; i++) {
        cnt[i - 9]++;
        bnt[i - 9]++;
    }

    long long ans = 0;
    for (int i = 1; i <= 18; i++) {
        if (delta % 10 == 0) {
            ans += bnt[9];
        } else {
            long long tmp = 10 - func(delta);
            ans += bnt[tmp + 9];
            ans += bnt[tmp - 1];
        }
        delta /= 10;
    }

    cout << ans << '\n';
    return 0;
}
