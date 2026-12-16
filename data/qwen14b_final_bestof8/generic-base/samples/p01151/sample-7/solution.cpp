#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<int>& cards, vector<int>& path, int sum) {
    if (path.size() == cards.size()) return true;
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] == 0 || (sum % cards[i] != 0)) continue;
        int temp = cards[i];
        cards[i] = 0;
        path.push_back(temp);
        if (dfs(cards, path, sum + temp)) return true;
        path.pop_back();
        cards[i] = temp;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    while (cin >> n && n != 0) {
        vector<int> cards(n);
        for (auto& c : cards) cin >> c;
        vector<int> path;
        if (dfs(cards, path, 0)) {
            for (auto& p : path) cout << p << ' ';
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
