#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    int cnt[26];
    Node() { memset(cnt, 0, sizeof(cnt)); }
};

Node merge(const Node &a, const Node &b) {
    Node res;
    for (int i = 0; i < 26; ++i) {
        res.cnt[i] = a.cnt[i] + b.cnt[i];
    }
    return res;
}

const int MAXN = 2e5 + 5;
string s;
int n;
Node tree[MAXN * 4];

void build(int node, int start, int end) {
    if (start == end) {
        tree[node].cnt[s[start] - 'a']++;
    } else {
        int mid = (start + end) / 2;
        build(node * 2, start, mid);
        build(node * 2 + 1, mid + 1, end);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }
}

Node query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return Node();
    }
    if (l <= start && end <= r) {
        return tree[node];
    }
    int mid = (start + end) / 2;
    Node q1 = query(node * 2, start, mid, l, r);
    Node q2 = query(node * 2 + 1, mid + 1, end, l, r);
    return merge(q1, q2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> s;
    n = s.size();
    build(1, 0, n - 1);

    ll l, r;
    cin >> l >> r;

    // Calculate the effective range after applying f^10^100
    ll period = n / 2;
    l = ((l - 1) % period) + 1;
    r = ((r - 1) % period) + 1;

    if (l > r) {
        swap(l, r);
    }

    Node result = query(1, 0, n - 1, l - 1, r - 1);
    for (int i = 0; i < 26; ++i) {
        cout << result.cnt[i];
        if (i < 25) cout << " ";
    }
    cout << "\n";

    return 0;
}
