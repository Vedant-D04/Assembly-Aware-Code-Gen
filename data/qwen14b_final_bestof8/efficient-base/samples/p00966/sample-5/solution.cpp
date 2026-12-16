#include <bits/stdc++.h>
using namespace std;

struct Node {
    int len;
    int link;
    map<char, int> go;
};

const int MAXN = 1005;
Node nodes[MAXN * 2];
int sz = 1, last = 0;

void add_char(char c) {
    int cur = ++sz, p = last;
    nodes[cur].len = nodes[last].len + 1;
    while (p != -1 && !nodes[p].go.count(c)) {
        nodes[p].go[c] = cur;
        p = nodes[p].link;
    }
    if (p == -1) {
        nodes[cur].link = 0;
    } else {
        int q = nodes[p].go[c];
        if (nodes[q].len == nodes[p].len + 1) {
            nodes[cur].link = q;
        } else {
            int clone = ++sz;
            nodes[clone] = nodes[q];
            nodes[clone].len = nodes[p].len + 1;
            while (p != -1 && nodes[p].go[c] == q) {
                nodes[p].go[c] = clone;
                p = nodes[p].link;
            }
            nodes[q].link = nodes[cur].link = clone;
        }
    }
    last = cur;
}

char ans[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    nodes[0].len = 0;
    nodes[0].link = -1;

    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        add_char(c);
        nodes[sz].len = x;
    }

    for (int i = 0; i < b; ++i) {
        int y;
        cin >> y;
        if (i == b - 1) break;
        int h;
        cin >> h;
        int cur = y;
        int p = last;
        while (p != -1 && !nodes[p].go.count(nodes[y].go.begin()->first)) {
            p = nodes[p].link;
        }
        if (p == -1) {
            continue;
        } else {
            int q = nodes[p].go[nodes[y].go.begin()->first];
            if (nodes[q].len == nodes[p].len + 1) {
                p = q;
            } else {
                int clone = ++sz;
                nodes[clone] = nodes[q];
                nodes[clone].len = nodes[p].len + 1;
                while (p != -1 && nodes[p].go[nodes[y].go.begin()->first] == q) {
                    nodes[p].go[nodes[y].go.begin()->first] = clone;
                    p = nodes[p].link;
                }
                nodes[q].link = nodes[cur].link = clone;
            }
        }
        nodes[cur].link = p;
    }

    fill(ans + 1, ans + n + 1, '?');
    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        ans[x] = c;
    }

    for (int i = 0; i < q; ++i) {
        int z;
        cin >> z;
        cout << ans[z];
    }
    cout << '\n';

    return 0;
}
