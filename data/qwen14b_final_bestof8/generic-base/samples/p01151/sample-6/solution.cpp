#include <bits/stdc++.h>
using namespace std;

bool dfs(int pos, vector<int>& cards, vector<int>& order, vector<bool>& used, int sum) {
    if (pos == cards.size()) return true;
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0)) {
            used[i] = true;
            order[pos] = cards[i];
            if (dfs(pos + 1, cards, order, used, sum + cards[i])) return true;
            used[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n && n > 0) {
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) cin >> cards[i];
        vector<int> order(n);
        vector<bool> used(n, false);
        if (dfs(0, cards, order, used, 0)) {
            for (int i = 0; i < n; ++i) cout << order[i] << (i < n - 1 ? ' ' : '\n');
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
