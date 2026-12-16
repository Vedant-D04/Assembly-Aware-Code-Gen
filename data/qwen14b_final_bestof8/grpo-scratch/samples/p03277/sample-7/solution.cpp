#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 5;

// Segment Tree with Lazy Propagation
struct SegmentTree {
    int seg[4 * MAXN];
    int lazy[4 * MAXN];

    void build(int node, int start, int end, vector<int>& arr) {
        if (start == end) {
            seg[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(2 * node, start, mid, arr);
            build(2 * node + 1, mid + 1, end, arr);
            seg[node] = min(seg[2 * node], seg[2 * node + 1]);
        }
    }

    void update_range(int node, int start, int end, int l, int r, int val) {
        if (lazy[node] != 0) {
            seg[node] += lazy[node];
            if (start != end) {
                lazy[2 * node] += lazy[node];
                lazy[2 * node + 1] += lazy[node];
            }
            lazy[node] = 0;
        }
        if (start > end || start > r || end < l)
            return;
        if (start >= l && end <= r) {
            seg[node] += val;
            if (start != end) {
                lazy[2 * node] += val;
                lazy[2 * node + 1] += val;
            }
            return;
        }
        int mid = (start + end) / 2;
        update_range(2 * node, start, mid, l, r, val);
        update_range(2 * node + 1, mid + 1, end, l, r, val);
        seg[node] = min(seg[2 * node], seg[2 * node + 1]);
    }

    int query(int node, int start, int end, int l, int r) {
        if (start > end || start > r || end < l)
            return INT_MAX;
        if (lazy[node] != 0) {
            seg[node] += lazy[node];
            if (start != end) {
                lazy[2 * node] += lazy[node];
                lazy[2 * node + 1] += lazy[node];
            }
            lazy[node] = 0;
        }
        if (start >= l && end <= r)
            return seg[node];
        int mid = (start + end) / 2;
        int p1 = query(2 * node, start, mid, l, r);
        int p2 = query(2 * node + 1, mid + 1, end, l, r);
        return min(p1, p2);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }

    SegmentTree st;
    st.build(1, 1, N, a);

    vector<int> medians;
    for (int l = 1; l <= N; ++l) {
        for (int r = l; r <= N; ++r) {
            int median = st.query(1, 1, N, l, r);
            medians.push_back(median);
        }
    }

    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];

    cout << median_of_medians << "\n";

    return 0;
}
