#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<bool>& used, vector<int>& path, int sum) {
    if (path.size() == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0 || path.empty())) {
            used[i] = true;
            path.push_back(cards[i]);
            if (dfs(cards, used, path, sum + cards[i])) {
                return true;
            }
            path.pop_back();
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
        vector<int> path;
        if (dfs(cards, used, path, 0)) {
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
