#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    int cnt[26];
    Node() { memset(cnt, 0, sizeof(cnt)); }
};

Node merge(Node &a, Node &b) {
    Node res;
    for (int i = 0; i < 26; ++i) {
        res.cnt[i] = a.cnt[i] + b.cnt[i];
    }
    return res;
}

const int MAXN = 200005;

string s;
int n;
int sa[MAXN], rk[MAXN], height[MAXN], ht[MAXN];

void buildSA(const string &str, int *sa, int *rk, int *height) {
    int m = 128, n = str.size();
    vector<int> cnt(m), tmp(n);
    for (int i = 0; i < n; ++i) cnt[str[i]]++;
    for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cnt[str[i]]] = i;
    for (int k = 1; k < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; ++i) tmp[p++] = i;
        for (int i = 0; i < n; ++i) if (sa[i] >= k) tmp[p++] = sa[i] - k;
        fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; ++i) cnt[rk[tmp[i]]]++;
        for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[tmp[i]]]] = tmp[i];
        swap(tmp, rk);
        p = 1, tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) tmp[sa[i]] = (rk[sa[i]] == rk[sa[i - 1]] && rk[sa[i] + k] == rk[sa[i - 1] + k]) ? p - 1 : p++;
        swap(rk, tmp);
        if (p == n) break;
        m = p;
    }
    for (int i = 0; i < n; ++i) rk[sa[i]] = i;
    for (int k = 0, i = 0; i < n; ++i) {
        if (rk[i] > 0) {
            int j = sa[rk[i] - 1];
            while (i + k < n && j + k < n && str[i + k] == str[j + k]) k++;
            height[rk[i]] = k;
            if (k > 0) k--;
        }
    }
}

void buildHT(int *height, int n, int *ht) {
    ht[0] = 0;
    for (int i = 1; i < n; ++i) {
        ht[i] = height[i] + ht[i - 1] - (ht[i - 1] > 0 ? height[rk[sa[i - 1]] + ht[i - 1]] : 0);
    }
}

Node segtree[MAXN << 2];

void build(int l, int r, int rt) {
    if (l == r) {
        segtree[rt].cnt[s[sa[l] - 1] - 'a'] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, rt << 1);
    build(mid + 1, r, rt << 1 | 1);
    segtree[rt] = merge(segtree[rt << 1], segtree[rt << 1 | 1]);
}

Node query(int L, int R, int l, int r, int rt) {
    if (L <= l && r <= R) return segtree[rt];
    int mid = (l + r) >> 1;
    Node res;
    if (L <= mid) res = merge(res, query(L, R, l, mid, rt << 1));
    if (R > mid) res = merge(res, query(L, R, mid + 1, r, rt << 1 | 1));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> s;
    n = s.size();
    buildSA(s + s, sa, rk, height);
    buildHT(height, n, ht);

    int l, r;
    cin >> l >> r;

    Node res;
    if (l <= n && r <= n) {
        res = query(l - 1, r - 1, 0, n - 1, 1);
    } else if (l > n && r > n) {
        int len = n / 2;
        int rep = (r - l + 1) / len;
        for (int i = 0; i < 26; ++i) res.cnt[i] = rep * segtree[1].cnt[i];
        int left = (r - l + 1) % len;
        if (left > 0) {
            Node tmp = query(n - left, n - 1, 0, n - 1, 1);
            for (int i = 0; i < 26; ++i) res.cnt[i] += tmp.cnt[i];
        }
    } else {
        int len = n / 2;
        int right = (n - l + 1);
        Node tmp = query(l - 1, n - 1, 0, n - 1, 1);
        for (int i = 0; i < 26; ++i) res.cnt[i] += tmp.cnt[i];
        int rep = (r - n) / len;
        for (int i = 0; i < 26; ++i) res.cnt[i] += rep * segtree[1].cnt[i];
        int left = (r - n) % len;
        if (left > 0) {
            tmp = query(n - left, n - 1, 0, n - 1, 1);
            for (int i = 0; i < 26; ++i) res.cnt[i] += tmp.cnt[i];
        }
    }

    for (int i = 0; i < 26; ++i) cout << res.cnt[i] << " ";
    cout << endl;

    return 0;
}
