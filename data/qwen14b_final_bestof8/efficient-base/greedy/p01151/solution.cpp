#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<int>& path, int sum, int index) {
    if (index == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (sum % cards[i] == 0 || sum == 0)) {
            path.push_back(cards[i]);
            int temp = cards[i];
            cards[i] = 0;
            if (dfs(cards, path, sum + temp, index + 1)) {
                return true;
            }
            cards[i] = temp;
            path.pop_back();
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
        vector<int> path;
        if (dfs(cards, path, 0, 0)) {
            for (int i = 0; i < path.size(); ++i) {
                cout << path[i];
                if (i < path.size() - 1) {
                    cout << ' ';
                }
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
