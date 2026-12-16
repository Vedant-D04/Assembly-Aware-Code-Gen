#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
const int MAXQ = 2e5 + 5;

vector<int> adj[MAXN];
int EulerTour[MAXN * 2], TimeIn[MAXN], TimeOut[MAXN];
int SegmentTree[MAXN * 8], Lazy[MAXN * 8];
int N, Q;

void dfs(int node, int parent, int &time) {
    TimeIn[node] = time++;
    EulerTour[TimeIn[node]] = node;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node, time);
        }
    }
    TimeOut[node] = time - 1;
}

void buildSegmentTree(int node, int start, int end) {
    if (start == end) {
        SegmentTree[node] = 0;
    } else {
        int mid = (start + end) / 2;
        buildSegmentTree(2 * node, start, mid);
        buildSegmentTree(2 * node + 1, mid + 1, end);
        SegmentTree[node] = SegmentTree[2 * node] + SegmentTree[2 * node + 1];
    }
}

void updateRange(int node, int start, int end, int l, int r, int val) {
    if (Lazy[node] != 0) {
        SegmentTree[node] += (end - start + 1) * Lazy[node];
        if (start != end) {
            Lazy[2 * node] += Lazy[node];
            Lazy[2 * node + 1] += Lazy[node];
        }
        Lazy[node] = 0;
    }
    if (start > end || start > r || end < l) return;
    if (l <= start && end <= r) {
        SegmentTree[node] += (end - start + 1) * val;
        if (start != end) {
            Lazy[2 * node] += val;
            Lazy[2 * node + 1] += val;
        }
        return;
    }
    int mid = (start + end) / 2;
    updateRange(2 * node, start, mid, l, r, val);
    updateRange(2 * node + 1, mid + 1, end, l, r, val);
    SegmentTree[node] = SegmentTree[2 * node] + SegmentTree[2 * node + 1];
}

int query(int node, int start, int end, int pos) {
    if (start > end || start > pos || end < pos) return 0;
    if (Lazy[node] != 0) {
        SegmentTree[node] += (end - start + 1) * Lazy[node];
        if (start != end) {
            Lazy[2 * node] += Lazy[node];
            Lazy[2 * node + 1] += Lazy[node];
        }
        Lazy[node] = 0;
    }
    if (start == end) {
        return SegmentTree[node];
    }
    int mid = (start + end) / 2;
    if (pos <= mid) return query(2 * node, start, mid, pos);
    else return query(2 * node + 1, mid + 1, end, pos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q;
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int time = 0;
    dfs(1, -1, time);
    buildSegmentTree(1, 0, N - 1);
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updateRange(1, 0, N - 1, TimeIn[p], TimeOut[p], x);
    }
    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << ' ';
        cout << query(1, 0, N - 1, TimeIn[i]);
    }
    cout << '\n';
    return 0;
}
