#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(const vector<int>& cards, int i, int sum) {
    return sum % cards[i] == 0;
}

bool dfs(vector<int>& cards, vector<int>& order, vector<bool>& used, int sum, int depth) {
    if (depth == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && canPlay(cards, i, sum)) {
            used[i] = true;
            order[depth] = cards[i];
            if (dfs(cards, order, used, sum + cards[i], depth + 1)) {
                return true;
            }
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
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }

        vector<int> order(N);
        vector<bool> used(N, false);
        if (dfs(cards, order, used, 0, 0)) {
            for (int i = 0; i < N; ++i) {
                cout << order[i] << (i < N - 1 ? ' ' : '\n');
            }
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
