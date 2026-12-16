#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<bool>& used, int sum, int idx) {
    if (idx == cards.size()) return true;
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0 || sum == 0)) {
            used[i] = true;
            if (dfs(cards, used, sum + cards[i], idx + 1)) return true;
            used[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }

        vector<bool> used(n, false);
        if (dfs(cards, used, 0, 0)) {
            for (int i = 0; i < n; ++i) {
                if (used[i]) cout << cards[i] << ' ';
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
