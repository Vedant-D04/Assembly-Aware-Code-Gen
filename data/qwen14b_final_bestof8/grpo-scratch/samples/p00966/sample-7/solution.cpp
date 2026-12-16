#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> known(n + 1, '?');
    for (int i = 0; i < a; ++i) {
        int pos;
        char ch;
        cin >> pos >> ch;
        known[pos] = ch;
    }

    vector<pair<int, int>> duplicates;
    for (int i = 0; i < b; ++i) {
        int y, h;
        cin >> y >> h;
        if (h != 0) {
            duplicates.emplace_back(y, h);
        }
    }

    for (const auto& [y, h] : duplicates) {
        for (int i = 0; i < n + 1 - y; ++i) {
            if (known[y + i] != '?' && known[h + i] == '?') {
                known[h + i] = known[y + i];
            } else if (known[h + i] != '?' && known[y + i] == '?') {
                known[y + i] = known[h + i];
            }
        }
    }

    string result;
    for (int i = 0; i < q; ++i) {
        int pos;
        cin >> pos;
        result += known[pos];
    }

    cout << result << endl;
    return 0;
}
