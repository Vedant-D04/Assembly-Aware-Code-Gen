#include <cstdio>
#include <vector>
#include <queue>

const int MAX_N = 200005;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    std::vector<int> adj[MAX_N];
    int a, b;
    for(int i = 0; i < n-1; ++i) {
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int cnt[MAX_N] = {0};
    for(int i = 0; i < q; ++i) {
        scanf("%d %d", &a, &b);
        cnt[a] += b;
    }

    std::vector<int> dist(n, -1);
    std::queue<int> que;
    dist[0] = 0;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : adj[v]) {
            if(dist[nv] != -1) continue;
            dist[nv] = dist[v] + 1;
            cnt[nv] += cnt[v];
            que.push(nv);
        }
    }

    for(int i = 1; i <= n; ++i) {
        printf("%d ", cnt[i]);
    }
    printf("\n");

    return 0;
}
