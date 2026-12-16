#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void dfs(int idx, int sum, vector<int>& cards, vector<bool>& used, vector<int>& result, bool& found) {
    if (idx == cards.size()) {
        found = true;
        return;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0 || sum == 0)) {
            used[i] = true;
            result.push_back(cards[i]);
            dfs(idx + 1, sum + cards[i], cards, used, result, found);
            if (found) return;
            result.pop_back();
            used[i] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    while (cin >> N) {
        if (N == 0) break;
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        sort(cards.begin(), cards.end());
        
        vector<bool> used(N, false);
        vector<int> result;
        bool found = false;
        dfs(0, 0, cards, used, result, found);
        
        if (found) {
            for (int i = 0; i < N; ++i) {
                cout << result[i];
                if (i < N - 1) cout << " ";
            }
        } else {
            cout << "No";
        }
        cout << "\n";
    }
    
    return 0;
}
