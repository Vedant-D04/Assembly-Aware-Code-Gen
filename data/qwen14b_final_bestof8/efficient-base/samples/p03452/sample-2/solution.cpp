#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> root(N + 1), rank(N + 1), diff(N + 1);

    // Initialize Union-Find structure
    for(int i = 1; i <= N; ++i){
        root[i] = i;
        rank[i] = 0;
        diff[i] = 0;
    }

    auto find = [&](int x) -> int {
        if(root[x] != x){
            int orig = root[x];
            root[x] = find(root[x]);
            diff[x] += diff[orig];
        }
        return root[x];
    };

    auto unite = [&](int x, int y, int d) -> bool {
        x = find(x);
        y = find(y);
        if(x == y){
            return diff[y] - diff[x] == d;
        }
        if(rank[x] < rank[y]){
            swap(x, y);
            d = -d;
        }
        root[y] = x;
        diff[y] = diff[x] + d;
        if(rank[x] == rank[y]){
            ++rank[x];
        }
        return true;
    };

    bool possible = true;
    for(int i = 0; i < M; ++i){
        int L, R, D;
        cin >> L >> R >> D;
        if(!unite(L, R, D)){
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes\n" : "No\n");

    return 0;
}
