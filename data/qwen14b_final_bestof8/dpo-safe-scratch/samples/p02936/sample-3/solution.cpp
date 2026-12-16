#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int next;
};

const int MAXN = 2e5 + 5;
Edge edges[MAXN * 2];
int head[MAXN], edgeCount = 0;
int N, Q;
int parent[MAXN], depth[MAXN];
int euler[MAXN * 2], firstOccurrence[MAXN], indexEuler = 0;
int tree[MAXN * 8];

void addEdge(int u, int v) {
    edges[edgeCount].to = v;
    edges[edgeCount].next = head[u];
    head[u] = edgeCount++;
}

void dfs(int node, int par, int d) {
    parent[node] = par;
    depth[node] = d;
    firstOccurrence[node] = indexEuler;
    euler[indexEuler++] = node;
    
    for (int i = head[node]; i != -1; i = edges[i].next) {
        int child = edges[i].to;
        if (child == par) continue;
        dfs(child, node, d + 1);
        euler[indexEuler++] = node;
    }
}

void buildTree(int node, int start, int end) {
    if (start == end) {
        tree[node] = euler[start];
    } else {
        int mid = (start + end) / 2;
        buildTree(node * 2, start, mid);
        buildTree(node * 2 + 1, mid + 1, end);
        
        if (depth[tree[node * 2]] <= depth[tree[node * 2 + 1]]) {
            tree[node] = tree[node * 2];
        } else {
            tree[node] = tree[node * 2 + 1];
        }
    }
}

int queryTree(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return -1;
    }
    if (l <= start && end <= r) {
        return tree[node];
    }
    
    int mid = (start + end) / 2;
    int left = queryTree(node * 2, start, mid, l, r);
    int right = queryTree(node * 2 + 1, mid + 1, end, l, r);
    
    if (left == -1) return right;
    if (right == -1) return left;
    
    if (depth[left] <= depth[right]) {
        return left;
    } else {
        return right;
    }
}

int LCA(int u, int v) {
    if (firstOccurrence[u] > firstOccurrence[v]) swap(u, v);
    return queryTree(1, 0, indexEuler - 1, firstOccurrence[u], firstOccurrence[v]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> N >> Q;
    memset(head, -1, sizeof(head));
    
    for (int i = 1; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
        addEdge(b, a);
    }
    
    dfs(1, -1, 0);
    buildTree(1, 0, indexEuler - 1);
    
    vector<pair<int, int>> updates(N + 1);
    
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[p].first += x;
    }
    
    vector<int> result(N + 1);
    
    for (int i = 1; i <= N; ++i) {
        result[i] = updates[i].first;
    }
    
    for (int i = 1; i <= N; ++i) {
        if (updates[i].second == 0) continue;
        int lca = LCA(i, parent[i]);
        result[lca] += updates[i].second;
    }
    
    for (int i = 1; i <= N; ++i) {
        if (parent[i] != -1) {
            result[parent[i]] += result[i];
        }
    }
    
    for (int i = 1; i <= N; ++i) {
        cout << result[i] << (i == N ? '\n' : ' ');
    }
    
    return 0;
}
