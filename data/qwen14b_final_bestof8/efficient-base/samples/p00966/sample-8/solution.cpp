#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> fixed(n + 1, '?');
    for (int i = 0; i < a; ++i) {
        int pos;
        char ch;
        cin >> pos >> ch;
        fixed[pos] = ch;
    }

    vector<pair<int, int>> duplicates;
    for (int i = 0; i < b; ++i) {
        int start, offset;
        cin >> start >> offset;
        duplicates.emplace_back(start, offset);
    }

    vector<char> result(q);
    for (int i = 0; i < q; ++i) {
        int pos;
        cin >> pos;
        result[i] = fixed[pos];
    }

    for (const auto& [start, offset] : duplicates) {
        int len = start - offset;
        for (int i = 0; i < len; ++i) {
            if (fixed[offset + i] != '?' && fixed[start + i] == '?') {
                fixed[start + i] = fixed[offset + i];
            } else if (fixed[start + i] != '?' && fixed[offset + i] == '?') {
                fixed[offset + i] = fixed[start + i];
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        int pos = result[i];
        if (fixed[pos] == '?') {
            cout << '?';
        } else {
            cout << fixed[pos];
        }
    }
    cout << '\n';

    return 0;
}
