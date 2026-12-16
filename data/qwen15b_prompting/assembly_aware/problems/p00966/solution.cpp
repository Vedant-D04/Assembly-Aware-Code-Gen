#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<int> positions(a);
    vector<char> letters(a);
    for (int i = 0; i < a; ++i) {
        cin >> positions[i] >> letters[i];
    }

    vector<pair<int, int>> duplicates(b);
    for (int i = 0; i < b; ++i) {
        cin >> duplicates[i].first >> duplicates[i].second;
    }

    unordered_map<int, char> memo;
    for (int i = 0; i < q; ++i) {
        int pos;
        cin >> pos;
        if (memo.find(pos) != memo.end()) {
            cout << memo[pos];
        } else {
            bool found = false;
            for (const auto& p : positions) {
                if (p == pos) {
                    cout << letters[p - 1];
                    found = true;
                    break;
                }
            }
            if (!found) {
                for (const auto& d : duplicates) {
                    if (pos >= d.first && pos <= d.second) {
                        cout << letters[d.first - 1];
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                cout << '?';
            }
            memo[pos] = '?';
        }
    }

    return 0;
}
