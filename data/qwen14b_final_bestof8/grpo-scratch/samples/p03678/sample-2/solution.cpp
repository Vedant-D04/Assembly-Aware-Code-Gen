#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    ll cnt[26];
    Node() { memset(cnt, 0, sizeof(cnt)); }
};

Node merge(const Node &a, const Node &b) {
    Node res;
    for (int i = 0; i < 26; ++i) {
        res.cnt[i] = a.cnt[i] + b.cnt[i];
    }
    return res;
}

void build(vector<Node> &seg, const string &s, int idx, int tl, int tr) {
    if (tl == tr) {
        seg[idx].cnt[s[tl] - 'a']++;
    } else {
        int tm = (tl + tr) / 2;
        build(seg, s, idx * 2, tl, tm);
        build(seg, s, idx * 2 + 1, tm + 1, tr);
        seg[idx] = merge(seg[idx * 2], seg[idx * 2 + 1]);
    }
}

Node query(vector<Node> &seg, int idx, int tl, int tr, int l, int r) {
    if (l > r) return Node();
    if (l == tl && r == tr) return seg[idx];
    int tm = (tl + tr) / 2;
    return merge(query(seg, idx * 2, tl, tm, l, min(r, tm)),
                 query(seg, idx * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
}

string doubleString(const string &s) {
    string res = s;
    res += s;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    ll l, r;
    cin >> l >> r;

    string doubled = doubleString(s);
    int n = doubled.size();

    vector<Node> seg(4 * n);
    build(seg, doubled, 1, 0, n - 1);

    // Calculate the effective range after applying f many times
    ll len = s.size();
    ll repeat = (r - l + 1) / len;
    ll remainder = (r - l + 1) % len;

    Node result = query(seg, 1, 0, n - 1, l - 1, l - 1 + remainder - 1);

    // Repeat the pattern
    for (int i = 0; i < 26; ++i) {
        result.cnt[i] *= repeat;
        if (remainder > 0) result.cnt[i] += seg[1].cnt[i];
    }

    for (int i = 0; i < 26; ++i) {
        cout << result.cnt[i] << (i == 25 ? '\n' : ' ');
    }

    return 0;
}
