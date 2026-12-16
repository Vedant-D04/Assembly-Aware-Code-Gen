#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned int uint;

const int MAXN = 100005;

template<class T, class U>
bool update(T &x, U v) {
    if (x < v) { x = v; return true; }
    return false;
}

template<class T, class U>
bool update(T &x, U v, bool(*cmp)(T, U)) {
    if (cmp(x, v)) { x = v; return true; }
    return false;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int n; cin >> n;
    vector<int> a(n);
    for(auto &x: a) cin >> x;
    
    set<int> ss;
    for(auto &x: a) ss.insert(x);
    vector<int> s{begin(ss), end(ss)};
    int m = s.size();
    
    vector<vector<int>> cnt(m + 1, vector<int>(m + 1));
    for(int i = 0; i < n; ++i){
        int x = lower_bound(begin(s), end(s), a[i]) - begin(s);
        for(int j = 0; j <= x; ++j) cnt[j][x]++;
    }
    for(int j = 0; j <= m; ++j) for(int i = m - 1; i >= 0; --i) cnt[i][j] += cnt[i + 1][j];
    for(int j = 0; j <= m; ++j) for(int i = 0; i < m; ++i) cnt[i][j] -= cnt[i][j + 1];
    
    int t = 0;
    for(int i = 0; i < m; ++i) for(int j = 0; j <= i; ++j) if(cnt[i][j] * 4 >= (i + j + 2) * (n - i + j)) ++t;
    int k = t / 2 + 1;
    t = 0;
    for(int i = 0; i < m; ++i) for(int j = 0; j <= i; ++j) if(cnt[i][j] * 4 >= (i + j + 2) * (n - i + j)){
        t++;
        if(t == k) {cout << s[i] << '\n'; return 0;}
    }
    return 0;
}
