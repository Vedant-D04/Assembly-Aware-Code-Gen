#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct FastIO {
    static const int SIZE = 1 << 17;
    char ibuf[SIZE], *iS, *iT, obuf[SIZE], *oS, *oT;
    FastIO() {
        iS = ibuf, iT = ibuf + fread(ibuf, 1, SIZE, stdin);
        oS = obuf, oT = obuf + SIZE;
    }
    ~FastIO() { fwrite(obuf, 1, oS - obuf, stdout); }
    inline char gc() {
        return iS == iT ? (iT = (iS = ibuf) + fread(ibuf, 1, SIZE, stdin), *iS++) : *iS++;
    }
    inline void pc(char x) {
        if (oS == oT) { fwrite(obuf, 1, SIZE, stdout); oS = obuf; }
        *oS++ = x;
    }
    template<typename T>
    inline FastIO &operator>>(T &x) {
        static char c, neg;
        while (c = gc(), isspace(c));
        if (c == '-') { neg = 1; c = gc(); }
        else neg = 0;
        for (x = 0; isdigit(c); c = gc()) x = x * 10 + c - '0';
        if (neg) x = -x;
        return *this;
    }
    template<typename T>
    inline FastIO &operator<<(T x) {
        static char buf[20];
        if (!x) return pc('0'), *this;
        if (x < 0) return pc('-'), *this << (-x);
        int len = 0;
        while (x) buf[len++] = x % 10 + '0', x /= 10;
        while (len--) pc(buf[len]);
        return *this;
    }
    inline FastIO &operator<<(char x) { return pc(x); }
    inline FastIO &operator<<(const char *x) {
        while (*x) pc(*x++);
        return *this;
    }
} io;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    io >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        io >> a[i];
    }

    vector<int> medians;
    for (int l = 0; l < n; ++l) {
        multiset<int> window;
        for (int r = l; r < n; ++r) {
            window.insert(a[r]);
            if (window.size() % 2 == 1) {
                auto it = window.begin();
                advance(it, window.size() / 2);
                medians.push_back(*it);
            }
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    io << medians[medians.size() / 2] << '\n';

    return 0;
}
