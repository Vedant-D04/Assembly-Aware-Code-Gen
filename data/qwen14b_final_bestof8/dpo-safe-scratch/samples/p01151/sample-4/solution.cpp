#include <bits/stdc++.h>
using namespace std;

bool dfs(vector<int> &cards, vector<int> &played, int index, int sum) {
    if (index == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != -1 && (sum == 0 || sum % cards[i] == 0)) {
            int temp = cards[i];
            cards[i] = -1;
            played.push_back(temp);
            if (dfs(cards, played, index + 1, sum + temp)) {
                return true;
            }
            played.pop_back();
            cards[i] = temp;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        vector<int> played;
        if (dfs(cards, played, 0, 0)) {
            for (int i = 0; i < played.size(); ++i) {
                cout << played[i] << (i == played.size() - 1 ? "\n" : " ");
            }
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
