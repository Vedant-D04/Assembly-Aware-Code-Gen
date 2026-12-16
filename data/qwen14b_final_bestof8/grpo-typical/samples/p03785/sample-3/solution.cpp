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
#define RALL(c) rbegin(c), rend(c)   // c++14
#define SZ(c) ((int)c.size())
#define EXIST(c, x) (c.find(x) != end(c))
#define dump(...)
const int DX[9] = {0, 1, 0, -1, 1, 1, -1, -1, 0}, DY[9] = {-1, 0, 1, 0, -1, 1, 1, -1, 0};
#define INF (1001001001)
#define INFLL (1001001001001001001ll)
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
template<class T> bool chmax(T &a, const T &b) { if (a < b) { a = b; return 1; } return 0; }
template<class T> bool chmin(T &a, const T &b) { if (b < a) { a = b; return 1; } return 0; }
//------------------------------------------------------------------------------
struct before_main_function {
    before_main_function() {
#ifdef int
#undef INF
#define INF INFLL
#define stoi stoll
#endif
        cin.tie(0); ios::sync_with_stdio(false);
        cout << setprecision(15) << fixed;
    }
} before_main_function;
//------------------------------------------------------------------------------

void insertionSort(vi &arr) {
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

signed main() {
    int N, C, K;
    cin >> N >> C >> K;
    vi T(N);
    cin >> T;
    insertionSort(T);
    int beg = 0;
    int ans = 0;
    int acc = C;
    REP(i, N) {
        acc -= 1;
        if (i == N - 1 || acc == 0 || T[i + 1] > T[beg] + K) {
            acc = C;
            ans++;
            dump(i, acc, ans, beg);
            beg = i + 1;
        }
    }
    cout << ans << '\n';
    return 0;
}
