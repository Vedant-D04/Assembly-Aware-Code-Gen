#include <bits/stdc++.h>
using namespace std;

struct Node {
    int ch[26] = {}, f = 0, len = 0;
};

vector<Node> tr;
int idx = 0, last = 0;

void extend(int c) {
    ++idx;
    tr[idx] = {};
    tr[idx].len = tr[last].len + 1;
    int p = last;
    while (p && !tr[p].ch[c]) tr[p].ch[c] = idx, p = tr[p].f;
    if (!p) tr[idx].f = 1;
    else {
        int q = tr[p].ch[c];
        if (tr[q].len == tr[p].len + 1) tr[idx].f = q;
        else {
            int clone = ++idx;
            tr[clone] = tr[q];
            tr[clone].len = tr[p].len + 1;
            tr[p].ch[c] = tr[idx].f = clone;
            while (p && tr[p].ch[c] == q) tr[p].ch[c] = clone, p = tr[p].f;
        }
    }
    last = idx;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    tr.resize(n + 10);
    tr[0] = { {}, 0, 0 };
    tr[1] = { {}, 0, -1 };

    vector<char> ans(n + 1, '?');
    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        ans[x] = c;
        extend(c - 'A');
    }

    for (int i = 0; i < b; ++i) {
        int y;
        cin >> y;
        int h;
        cin >> h;
        if (h == 0) continue;
        for (int j = 0; j < y - h; ++j) {
            if (ans[y + j] == '?') ans[y + j] = ans[h + j];
        }
        extend(ans[y - 1] - 'A');
    }

    for (int i = 0; i < q; ++i) {
        int z;
        cin >> z;
        cout << ans[z];
    }
    cout << '\n';

    return 0;
}
