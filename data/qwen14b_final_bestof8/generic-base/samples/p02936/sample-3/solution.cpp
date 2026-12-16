#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int start, end;
};

vector<Node> nodes;
vector<int> A, lazy;

void build(int node, int start, int end) {
    nodes[node].start = start;
    nodes[node].end = end;
    if (start == end) {
        A[start] = 0;
        lazy[node] = 0;
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        A[start] = 0;
        lazy[node] = 0;
    }
}

void push_down(int node) {
    if (lazy[node] != 0) {
        if (nodes[node].start != nodes[node].end) {
            lazy[2 * node] += lazy[node];
            lazy[2 * node + 1] += lazy[node];
        }
        A[nodes[node].start] += lazy[node];
        for (int i = nodes[node].start + 1; i <= nodes[node].end; ++i) {
            A[i] += lazy[node];
        }
        lazy[node] = 0;
    }
}

void update_range(int node, int start, int end, int inc) {
    if (start > nodes[node].end || end < nodes[node].start) return;
    if (start <= nodes[node].start && nodes[node].end <= end) {
        lazy[node] += inc;
        push_down(node);
    } else {
        push_down(node);
        update_range(2 * node, start, end, inc);
        update_range(2 * node + 1, start, end, inc);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<vector<int>> adj(N + 1);
    nodes.resize(4 * N);
    A.resize(N + 1);
    lazy.resize(4 * N);

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> in_time(N + 1), out_time(N + 1);
    int timer = 0;

    function<void(int, int)> dfs = [&](int u, int p) {
        in_time[u] = ++timer;
        for (int v : adj[u]) {
            if (v == p) continue;
            dfs(v, u);
        }
        out_time[u] = timer;
    };

    dfs(1, -1);

    build(1, 1, N);

    while (Q--) {
        int p, x;
        cin >> p >> x;
        update_range(1, in_time[p], out_time[p], x);
    }

    for (int i = 1; i <= N; ++i) {
        cout << A[in_time[i]] << (i == N ? '\n' : ' ');
    }

    return 0;
}
