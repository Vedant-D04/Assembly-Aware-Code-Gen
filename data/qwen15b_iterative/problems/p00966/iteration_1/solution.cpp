#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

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

    unordered_map<string, bool> seen;
    for (int i = 0; i < q; ++i) {
        int pos;
        cin >> pos;
        string current = "";
        for (int j = 0; j < n; ++j) {
            if (positions[j] == pos) {
                current += letters[j];
            }
        }

        // Check if the current string is already seen
        if (seen.find(current) != seen.end()) {
            cout << '?';
        } else {
            seen[current] = true;
            cout << current[0];
        }
    }

    return 0;
}
