#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> fixed(n + 1, '?');
    vector<pair<int, int>> duplicates(b);

    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        fixed[x] = c;
    }

    for (int i = 0; i < b; ++i) {
        cin >> duplicates[i].first >> duplicates[i].second;
    }

    // Process the duplicate hints
    for (const auto& [y, h] : duplicates) {
        int len = y - (h == 0 ? 1 : h);
        for (int i = 0; i < len; ++i) {
            if (fixed[y + i] == '?' && fixed[h + i] != '?') {
                fixed[y + i] = fixed[h + i];
            } else if (fixed[y + i] != '?' && fixed[h + i] == '?') {
                fixed[h + i] = fixed[y + i];
            } else if (fixed[y + i] != '?' && fixed[h + i] != '?' && fixed[y + i] != fixed[h + i]) {
                // This case should not happen as per the problem statement
                assert(false);
            }
        }
    }

    string result(q, '?');
    for (int i = 0; i < q; ++i) {
        int z;
        cin >> z;
        result[i] = fixed[z];
    }

    cout << result << endl;

    return 0;
}
