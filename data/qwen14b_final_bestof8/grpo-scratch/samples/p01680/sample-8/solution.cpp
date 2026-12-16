#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

vector<int> dsu;
vector<bool> visited;

int find(int x) {
    return dsu[x] == x ? x : dsu[x] = find(dsu[x]);
}

void unite(int x, int y) {
    int px = find(x), py = find(y);
    if (px != py) {
        dsu[py] = px;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    while (cin >> N >> M && !(N == 0 && M == 0)) {
        dsu.assign(N + 1, 0);
        visited.assign(N + 1, false);
        for (int i = 1; i <= N; ++i) {
            dsu[i] = i;
        }

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            unite(a, b);
        }

        set<int> uniqueGroups;
        for (int i = 1; i <= N; ++i) {
            uniqueGroups.insert(find(i));
        }

        long long result = 1;
        for (auto group : uniqueGroups) {
            result = (result * 2) % MOD;
        }
        cout << result << '\n';
    }
}
