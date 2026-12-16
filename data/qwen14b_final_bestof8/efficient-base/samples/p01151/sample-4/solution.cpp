#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<int>& cards, vector<bool>& used, int sum, int depth) {
    if (depth == cards.size()) return true;
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && sum % cards[i] == 0) {
            used[i] = true;
            if (dfs(cards, used, sum + cards[i], depth + 1)) return true;
            used[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) cin >> cards[i];
        sort(cards.begin(), cards.end());

        vector<bool> used(N, false);
        bool found = false;
        for (int i = 0; i < N && !found; ++i) {
            used[i] = true;
            found = dfs(cards, used, cards[i], 1);
            used[i] = false;
        }

        if (found) {
            for (int i = 0; i < N; ++i) {
                if (used[i]) cout << cards[i] << (i < N - 1 ? ' ' : '\n');
            }
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
