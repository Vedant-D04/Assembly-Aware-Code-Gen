#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct FastIO {
    static constexpr int BS = 1 << 16;
    char ibuf[BS], *iitr = ibuf, *iend = ibuf;
    char obuf[BS], *oitr = obuf, *oend = obuf + BS - 1;

    FastIO() { ios::sync_with_stdio(false); cin.tie(nullptr); }
    ~FastIO() { flush(); }

    inline char gc() {
        if (iitr == iend) {
            iitr = ibuf;
            iend = ibuf + fread(ibuf, 1, BS, stdin);
            if (iitr == iend) return EOF;
        }
        return *iitr++;
    }

    template<class T> inline void rd(T &x) {
        x = 0; bool f = false;
        char c = gc();
        while (!isdigit(c)) { if (c == '-') f = true; c = gc(); }
        while (isdigit(c)) { x = x * 10 + c - '0'; c = gc(); }
        if (f) x = -x;
    }

    inline void write(char c) {
        if (oitr == oend) { fwrite(obuf, 1, BS, stdout); oitr = obuf; }
        *oitr++ = c;
    }

    template<class T> inline void wt(T x) {
        if (x < 0) write('-'), x = -x;
        if (x == 0) return write('0');
        int len = 0;
        while (x) buf[len++] = x % 10 + '0', x /= 10;
        while (len) write(buf[--len]);
    }

    inline void flush() {
        if (oitr != obuf) fwrite(obuf, 1, oitr - obuf, stdout);
    }
} io;

int main() {
    int n;
    io.rd(n);
    vector<int> a(n);
    for (int i = 0; i < n; ++i) io.rd(a[i]);

    // Compute the median of each subarray
    vector<int> medians;
    for (int l = 0; l < n; ++l) {
        multiset<int> window;
        for (int r = l; r < n; ++r) {
            window.insert(a[r]);
            if (window.size() % 2 == 1) {
                auto it = window.begin();
                advance(it, window.size() / 2);
                medians.push_back(*it);
            } else {
                auto it1 = window.begin();
                advance(it1, window.size() / 2 - 1);
                auto it2 = window.begin();
                advance(it2, window.size() / 2);
                medians.push_back((*it1 + *it2) / 2);
            }
        }
    }

    // Find the median of the medians
    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    int result = medians[medians.size() / 2];
    io.wt(result);
    io.write('\n');
    return 0;
}
