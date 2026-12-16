#include <cstdio>
#include <cstring>
#include <string>
#include <cmath>
#include <cassert>
#include <iostream>
#include <algorithm>
#include <stack>
#include <queue>
#include <vector>
#include <set>
#include <map>
#include <bitset>
using namespace std;

#define repl(i,a,b) for(int i=(int)(a);i<(int)(b);i++)
#define rep(i,n) repl(i,0,n)
#define mp(a,b) make_pair(a,b)
#define pb(a) push_back(a)
#define all(x) (x).begin(),(x).end()
#define dbg(x) cout<<#x"="<<x<<endl
#define fi first
#define se second

#define INF 1e+9

typedef pair<int, long> P;

int r, c, n;
long minr = INF, minc = INF;
vector<int> x, y;
vector<long> a;
vector<vector<P>> v; // vertex
vector<long> w; // weight of vertex
vector<bool> visited;

inline void dfs(int to, long weight) {
    visited[to] = true;
    w[to] = weight;
    if (to < r) minr = min(minr, w[to]);
    else minc = min(minc, w[to]);
    for (auto nxt : v[to]) {
        if (!visited[nxt.first]) dfs(nxt.first, nxt.second - weight);
    }
}

int main() {
    cin >> r >> c >> n;
    x.resize(n), y.resize(n), a.resize(n);
    v.resize(r + c), w.resize(r + c, INF), visited.resize(r + c, false);

    rep(i, n) {
        scanf("%d %d %ld", &x[i], &y[i], &a[i]);
        x[i]--; y[i]--;
        v[x[i]].pb(mp(y[i] + r, a[i]));
        v[y[i] + r].pb(mp(x[i], a[i]));
    }

    rep(i, r + c) {
        if (!visited[i]) {
            minr = INF, minc = INF;
            dfs(i, 0);
            if (minr + minc < 0) {
                cout << "No" << '\n';
                return 0;
            }
        }
    }

    rep(i, n) {
        if (w[x[i]] + w[y[i] + r] != a[i]) {
            cout << "No" << '\n';
            return 0;
        }
    }

    cout << "Yes" << '\n';

    return 0;
}
