#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<int>& cards, vector<int>& path, int sum) {
    if (path.size() == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (sum == 0 || sum % cards[i] == 0)) {
            int temp = cards[i];
            cards[i] = 0;
            path.push_back(temp);
            if (dfs(cards, path, sum + temp)) {
                return true;
            }
            path.pop_back();
            cards[i] = temp;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    while (cin >> n && n != 0) {
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }
        vector<int> path;
        if (dfs(cards, path, 0)) {
            for (int i = 0; i < path.size(); ++i) {
                cout << path[i];
                if (i < path.size() - 1) {
                    cout << " ";
                }
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
