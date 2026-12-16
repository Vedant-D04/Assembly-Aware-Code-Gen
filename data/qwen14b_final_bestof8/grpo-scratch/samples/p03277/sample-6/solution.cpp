#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
const int MAXV = 1e9 + 5;

int n;
int a[MAXN];
int cnt[MAXV];
int segtree[4 * MAXV];

void build(int node, int start, int end) {
    if (start == end) {
        segtree[node] = cnt[start];
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        segtree[node] = segtree[2 * node] + segtree[2 * node + 1];
    }
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        segtree[node] += val;
    } else {
        int mid = (start + end) / 2;
        if (start <= idx && idx <= mid) {
            update(2 * node, start, mid, idx, val);
        } else {
            update(2 * node + 1, mid + 1, end, idx, val);
        }
        segtree[node] = segtree[2 * node] + segtree[2 * node + 1];
    }
}

int query(int node, int start, int end, int k) {
    if (start == end) {
        return start;
    }
    int mid = (start + end) / 2;
    if (k <= segtree[2 * node]) {
        return query(2 * node, start, mid, k);
    } else {
        return query(2 * node + 1, mid + 1, end, k - segtree[2 * node]);
    }
}

int findMedian(int l, int r) {
    for (int i = 1; i <= MAXV; ++i) {
        cnt[i] = 0;
    }
    for (int i = l; i <= r; ++i) {
        cnt[a[i]]++;
    }
    build(1, 1, MAXV);
    int mid = (r - l + 1) / 2;
    if ((r - l + 1) % 2 == 1) {
        return query(1, 1, MAXV, mid + 1);
    } else {
        int first = query(1, 1, MAXV, mid);
        int second = query(1, 1, MAXV, mid + 1);
        return max(first, second);
    }
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    
    vector<int> medians;
    for (int l = 1; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
            medians.push_back(findMedian(l, r));
        }
    }
    
    sort(medians.begin(), medians.end());
    int m = medians.size();
    int median_of_medians = medians[m / 2];
    
    cout << median_of_medians << endl;
    
    return 0;
}
