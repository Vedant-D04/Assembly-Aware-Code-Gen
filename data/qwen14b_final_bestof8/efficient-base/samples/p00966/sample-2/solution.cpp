#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 1001;
const char UNKNOWN = '?';

char known[MAXN];
int pos[MAXN];
bool fixed[MAXN];

void process_hints(int n, int a, int b, int q, vector<pair<int, char>>& letter_hints, vector<pair<int, int>>& substring_hints, vector<int>& query_positions) {
    memset(known, UNKNOWN, sizeof(known));
    memset(fixed, false, sizeof(fixed));

    // Process letter hints
    for (const auto& [x, c] : letter_hints) {
        known[x] = c;
        fixed[x] = true;
    }

    // Process substring hints
    for (const auto& [y, h] : substring_hints) {
        if (h == 0) continue;
        int len = (y == substring_hints.size()) ? n + 1 - y : substring_hints[y].first - y;
        for (int i = 0; i < len; ++i) {
            if (!fixed[y + i]) {
                known[y + i] = known[h + i];
                fixed[y + i] = true;
            }
        }
    }

    // Output the results for query positions
    for (int z : query_positions) {
        cout << known[z];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int, char>> letter_hints(a);
    for (int i = 0; i < a; ++i) {
        cin >> letter_hints[i].first >> letter_hints[i].second;
    }

    vector<pair<int, int>> substring_hints(b);
    for (int i = 0; i < b; ++i) {
        cin >> substring_hints[i].first >> substring_hints[i].second;
    }

    vector<int> query_positions(q);
    for (int i = 0; i < q; ++i) {
        cin >> query_positions[i];
    }

    process_hints(n, a, b, q, letter_hints, substring_hints, query_positions);

    return 0;
}
