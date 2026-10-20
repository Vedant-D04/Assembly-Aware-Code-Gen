#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
vector<pair<int, int>> adj[MAXN];
int depth[MAXN], parent[MAXN], heavy[MAXN], size[MAXN];
int chainHead[MAXN], posInChain[MAXN], chainId[MAXN], chainPos[MAXN];
int segTree[4 * MAXN];

void dfs(int node, int par, int d) {
    depth[node] = d;
    parent[node] = par;
    ::size[node] = 1;
    heavy[node] = -1;
    int maxChildSize = 0;
    for (auto &child : adj[node]) {
        if (child.first != par) {
            dfs(child.first, node, d + 1);
            ::size[node] += ::size[child.first];
            if (::size[child.first] > maxChildSize) {
                maxChildSize = ::size[child.first];
                heavy[node] = child.first;
            }
        }
    }
}

void hld(int node, int par, int chain) {
    chainHead[chain] = node;
    chainId[node] = chain;
    posInChain[node] = chainPos[chain]++;
    if (heavy[node] != -1) {
        hld(heavy[node], node, chain);
    }
    for (auto &child : adj[node]) {
        if (child.first != par && child.first != heavy[node]) {
            hld(child.first, node, child.first);
        }
    }
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        segTree[node] = val;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) {
        update(2 * node, start, mid, idx, val);
    } else {
        update(2 * node + 1, mid + 1, end, idx, val);
    }
    segTree[node] = max(segTree[2 * node], segTree[2 * node + 1]);
}

int query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return 0;
    }
    if (l <= start && end <= r) {
        return segTree[node];
    }
    int mid = (start + end) / 2;
    return max(query(2 * node, start, mid, l, r), query(2 * node + 1, mid + 1, end, l, r));
}

int lca(int u, int v) {
    while (chainId[u] != chainId[v]) {
        if (depth[chainHead[chainId[u]]] < depth[chainHead[chainId[v]]]) {
            swap(u, v);
        }
        u = parent[chainHead[chainId[u]]];
    }
    return depth[u] < depth[v] ? u : v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    for (int i = 0; i < n - 1; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].emplace_back(b, c);
        adj[b].emplace_back(a, c);
    }
    
    dfs(1, -1, 0);
    hld(1, -1, 0);
    
    for (int i = 1; i <= n; ++i) {
        update(1, 0, n - 1, posInChain[i], depth[i]);
    }
    
    vector<int> dist(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        for (auto &child : adj[i]) {
            int j = child.first;
            int w = child.second;
            int l = lca(i, j);
            int d1 = depth[i] - depth[l];
            int d2 = depth[j] - depth[l];
            dist[i] = max(dist[i], d1 + d2 + w);
            dist[j] = max(dist[j], d1 + d2 + w);
        }
    }
    
    sort(dist.begin(), dist.end());
    cout << dist[n - 1] << '\n';
    
    return 0;
}
