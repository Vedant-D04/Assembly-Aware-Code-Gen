#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2e5 + 5;
const int MAXQ = 2e5 + 5;

vector<int> adj[MAXN];
int inTime[MAXN], outTime[MAXN], timer = 0;
int euler[MAXQ * 2], depth[MAXQ * 2];
int segTree[MAXQ * 8];

void dfs(int node, int d) {
    inTime[node] = timer;
    euler[timer] = node;
    depth[timer] = d;
    timer++;
    
    for (int child : adj[node]) {
        dfs(child, d + 1);
        euler[timer] = node;
        depth[timer] = d;
        timer++;
    }
    
    outTime[node] = timer - 1;
}

void build(int node, int start, int end) {
    if (start == end) {
        segTree[node] = depth[start];
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        segTree[node] = min(segTree[2 * node], segTree[2 * node + 1]);
    }
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        segTree[node] += val;
    } else {
        int mid = (start + end) / 2;
        if (idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);
        segTree[node] = min(segTree[2 * node], segTree[2 * node + 1]);
    }
}

int query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) return INT_MAX;
    if (l <= start && end <= r) return segTree[node];
    int mid = (start + end) / 2;
    int p1 = query(2 * node, start, mid, l, r);
    int p2 = query(2 * node + 1, mid + 1, end, l, r);
    return min(p1, p2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, Q;
    cin >> N >> Q;
    
    for (int i = 1; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    dfs(1, 0);
    
    build(1, 0, timer - 1);
    
    vector<pair<int, pair<int, int>>> updates(Q);
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[i] = {inTime[p], {outTime[p], x}};
    }
    
    sort(updates.begin(), updates.end());
    
    vector<int> ans(N + 1, 0);
    for (auto &update : updates) {
        int l = update.first;
        int r = update.second.first;
        int val = update.second.second;
        
        while (query(1, 0, timer - 1, l, r) != depth[l]) {
            int idx = query(1, 0, timer - 1, l, r);
            ans[euler[idx]] += val;
            update(1, 0, timer - 1, idx, -depth[euler[idx]]);
        }
        
        ans[euler[l]] += val;
        update(1, 0, timer - 1, l, -depth[euler[l]]);
    }
    
    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << " ";
        cout << ans[i];
    }
    cout << "\n";
    
    return 0;
}
