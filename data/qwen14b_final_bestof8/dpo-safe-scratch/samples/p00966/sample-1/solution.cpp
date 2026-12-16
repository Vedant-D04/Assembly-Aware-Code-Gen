#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e6 + 5;
const char UNK = '?';

int n, a, b, q;
char str[MAXN];
pair<int, char> pos_hints[MAXN];
pair<int, int> sub_hints[MAXN];
int query_pos[MAXN];

void solve() {
    // Initialize the string with unknown characters
    for (int i = 1; i <= n; ++i) {
        str[i] = UNK;
    }

    // Apply position hints
    for (int i = 0; i < a; ++i) {
        int pos = pos_hints[i].first;
        char ch = pos_hints[i].second;
        str[pos] = ch;
    }

    // Process substring hints
    for (int i = 0; i < b; ++i) {
        int y = sub_hints[i].first;
        int h = sub_hints[i].second;
        if (h != 0) {
            int len = (i < b - 1) ? (sub_hints[i + 1].first - y) : (n + 1 - y);
            for (int j = 0; j < len; ++j) {
                if (str[y + j] == UNK && str[h + j] != UNK) {
                    str[y + j] = str[h + j];
                } else if (str[y + j] != UNK && str[h + j] == UNK) {
                    str[h + j] = str[y + j];
                } else if (str[y + j] != UNK && str[h + j] != UNK && str[y + j] != str[h + j]) {
                    // This case should not happen as per the problem statement
                    assert(false);
                }
            }
        }
    }

    // Output the results for the query positions
    for (int i = 0; i < q; ++i) {
        int pos = query_pos[i];
        cout << str[pos];
    }
    cout << endl;
}

int main() {
    cin >> n >> a >> b >> q;
    for (int i = 0; i < a; ++i) {
        cin >> pos_hints[i].first >> pos_hints[i].second;
    }
    for (int i = 0; i < b; ++i) {
        cin >> sub_hints[i].first >> sub_hints[i].second;
    }
    for (int i = 0; i < q; ++i) {
        cin >> query_pos[i];
    }
    solve();
    return 0;
}
