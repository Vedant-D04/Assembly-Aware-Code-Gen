#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MAXN = 1001;
const char UNKNOWN = '?';

char secret[MAXN];

void solve(int n, int a, int b, int q, const vector<pair<int, char>>& positionHints, const vector<pair<int, int>>& substringHints, const vector<int>& queryPositions) {
    // Initialize the secret string with unknown characters
    fill(secret, secret + MAXN, UNKNOWN);

    // Apply position hints
    for (const auto& hint : positionHints) {
        secret[hint.first] = hint.second;
    }

    // Apply substring hints
    for (const auto& hint : substringHints) {
        int y = hint.first;
        int h = hint.second;
        if (h == 0) continue;
        int len = (y == b ? n + 1 - y : substringHints[y].first - y);
        for (int i = 0; i < len; ++i) {
            if (secret[y + i] == UNKNOWN) {
                secret[y + i] = secret[h + i];
            }
        }
    }

    // Output the results for the query positions
    for (int pos : queryPositions) {
        cout << secret[pos];
    }
    cout << endl;
}

int main() {
    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int, char>> positionHints(a);
    for (int i = 0; i < a; ++i) {
        cin >> positionHints[i].first >> positionHints[i].second;
    }

    vector<pair<int, int>> substringHints(b + 1);
    for (int i = 0; i < b; ++i) {
        cin >> substringHints[i].first >> substringHints[i].second;
    }

    vector<int> queryPositions(q);
    for (int i = 0; i < q; ++i) {
        cin >> queryPositions[i];
    }

    solve(n, a, b, q, positionHints, substringHints, queryPositions);

    return 0;
}
