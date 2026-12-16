#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
using vi = vector<int>;
using vl = vector<long long>;
using pii = pair<int, int>;
using pll = pair<long long, long long>;

#define ITR(i, c) for (auto i = begin(c); i != end(c); ++i)
#define FORE(x, c) for (auto &x : c)
#define FOR(i, a, n) for (int i = a, i##_len = (int)(n); i < i##_len; ++i)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) for (int i = (int)(n); i >= 0; --i)
#define ALL(c) begin(c), end(c)
#define RALL(c) rbegin(c), rend(c)
#define SZ(c) ((int)c.size())
#define EXIST(c, x) (c.find(x) != end(c))
#define dump(...)

const int DX[9] = {0, 1, 0, -1, 1, 1, -1, -1, 0}, DY[9] = {-1, 0, 1, 0, -1, 1, 1, -1, 0};
const int INF = (1001001001);
const ll INFLL = (1001001001001001001ll);

template<class T> ostream& operator<<(ostream &os, const vector<T> &v) {
    ITR(i, v) os << *i << (i == end(v) - 1 ? "" : " ");
    return os;
}

template<class T> istream& operator>>(istream &is, vector<T> &v) {
    ITR(i, v) is >> *i;
    return is;
}

template<class T> istream& operator>>(istream &is, pair<T, T> &p) {
    is >> p.first >> p.second;
    return is;
}

template<class T> bool chmax(T &a, const T &b) {
    if (a < b) { a = b; return 1; }
    return 0;
}

template<class T> bool chmin(T &a, const T &b) {
    if (b < a) { a = b; return 1; }
    return 0;
}

struct before_main_function {
    before_main_function() {
        cin.tie(0); ios::sync_with_stdio(false);
        cout << setprecision(15) << fixed;
    }
} before_main_function;

inline void add_bus(int &ans, int &beg, int i, int N, int C, const vi &T) {
    if (i == N - 1 || T[i + 1] > T[beg] + C) {
        ans++;
        beg = i + 1;
    }
}

signed main() {
    int N, C, K;
    cin >> N >> C >> K;
    vi T(N);
    cin >> T;
    sort(ALL(T));
    int beg = 0;
    int ans = 0;
    REP(i, N) {
        add_bus(ans, beg, i, N, K, T);
    }
    cout << ans << '\n';
    return 0;
}
