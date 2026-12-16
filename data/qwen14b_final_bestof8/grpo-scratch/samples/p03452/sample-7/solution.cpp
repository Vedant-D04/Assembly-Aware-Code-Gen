#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> parent(N + 1);
    vector<int> rank(N + 1, 0);
    vector<int> diff(N + 1, 0);

    for(int i = 1; i <= N; ++i) {
        parent[i] = i;
    }

    auto find = [&](int x) -> int {
        if(parent[x] != x) {
            int par = find(parent[x]);
            diff[x] += diff[parent[x]];
            parent[x] = par;
        }
        return parent[x];
    };

    auto unite = [&](int x, int y, int d) -> bool {
        int rx = find(x), ry = find(y);
        if(rx == ry) {
            return (diff[y] - diff[x]) == d;
        }
        if(rank[rx] > rank[ry]) {
            parent[ry] = rx;
            diff[ry] = d + diff[x] - diff[y];
        } else {
            parent[rx] = ry;
            diff[rx] = -d + diff[y] - diff[x];
            if(rank[rx] == rank[ry]) {
                rank[ry]++;
            }
        }
        return true;
    };

    bool possible = true;
    for(int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        if(!unite(L, R, D)) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << endl;
    return 0;
}
