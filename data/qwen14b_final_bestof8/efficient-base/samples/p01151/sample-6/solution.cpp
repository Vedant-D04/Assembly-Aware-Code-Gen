#include <bits/stdc++.h>
using namespace std;

bool dfs(int idx, int sum, vector<int>& cards, vector<int>& res, vector<bool>& used) {
    if (idx == cards.size()) return true;
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0)) {
            used[i] = true;
            res.push_back(cards[i]);
            if (dfs(idx + 1, sum + cards[i], cards, res, used)) return true;
            res.pop_back();
            used[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;
        vector<int> cards(N);
        for (auto& card : cards) cin >> card;
        vector<int> res;
        vector<bool> used(N, false);
        if (dfs(0, 0, cards, res, used)) {
            for (int i = 0; i < res.size(); ++i) {
                cout << res[i];
                if (i != res.size() - 1) cout << ' ';
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
