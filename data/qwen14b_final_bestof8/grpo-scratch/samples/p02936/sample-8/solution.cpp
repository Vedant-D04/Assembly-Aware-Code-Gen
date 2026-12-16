#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_N = 2e5 + 5;

vector<int> adj[MAX_N];
int lazy[MAX_N];
int counter[MAX_N];

void dfs(int node, int parent) {
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
            counter[node] += counter[child];
        }
    }
}

void update(int node, int parent, int start, int end, int l, int r, int val) {
    if (start > end || start > r || end < l) return;
    if (start >= l && end <= r) {
        lazy[node] += val;
        return;
    }
    int mid = (start + end) / 2;
    update(2 * node, node, start, mid, l, r, val);
    update(2 * node + 1, node, mid + 1, end, l, r, val);
    counter[node] = counter[2 * node] + counter[2 * node + 1] + lazy[node];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        update(1, 0, 1, N, p, N, x);
    }

    dfs(1, 0);

    for (int i = 1; i <= N; ++i) {
        cout << counter[i] << (i == N ? "\n" : " ");
    }

    return 0;
}
