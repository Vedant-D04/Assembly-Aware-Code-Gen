#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<bool>& used, vector<int>& result, int current_sum) {
    if (result.size() == cards.size()) {
        return true;
    }

    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (current_sum % cards[i] == 0 || result.empty())) {
            used[i] = true;
            result.push_back(cards[i]);
            if (dfs(cards, used, result, current_sum + cards[i])) {
                return true;
            }
            result.pop_back();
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
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }

        vector<bool> used(N, false);
        vector<int> result;
        
        if (dfs(cards, used, result, 0)) {
            for (int i = 0; i < result.size(); ++i) {
                cout << result[i];
                if (i < result.size() - 1) cout << " ";
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
