#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<int>& order, int idx, int sum) {
    if (idx == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (sum % cards[i] == 0 || sum == 0)) {
            order[idx] = cards[i];
            int tmp = cards[i];
            cards[i] = 0;
            if (dfs(cards, order, idx + 1, sum + tmp)) {
                return true;
            }
            cards[i] = tmp;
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
        if (dfs(cards, order, 0, 0)) {
            for (int i = 0; i < N; ++i) {
                cout << order[i] << (i == N - 1 ? '\n' : ' ');
            }
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
