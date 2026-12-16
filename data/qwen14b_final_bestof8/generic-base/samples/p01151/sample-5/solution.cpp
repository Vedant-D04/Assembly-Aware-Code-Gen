#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool can_play(const vector<int>& cards, int i, int sum) {
    return sum % cards[i] == 0;
}

bool dfs(vector<int>& cards, vector<int>& order, int pos, int sum) {
    if (pos == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (order[i] == -1 && can_play(cards, i, sum)) {
            order[i] = pos;
            if (dfs(cards, order, pos + 1, sum + cards[i])) {
                return true;
            }
            order[i] = -1;
        }
    }
    return false;
}

void solve() {
    int n;
    cin >> n;
    if (n == 0) return;
    vector<int> cards(n);
    for (auto& x : cards) cin >> x;
    vector<int> order(n, -1);
    if (dfs(cards, order, 0, 0)) {
        for (int i = 0; i < n; ++i) {
            if (i > 0) cout << ' ';
            cout << cards[order[i]];
        }
        cout << '\n';
    } else {
        cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (true) {
        solve();
        if (cin.peek() == EOF) break;
    }
    return 0;
}
