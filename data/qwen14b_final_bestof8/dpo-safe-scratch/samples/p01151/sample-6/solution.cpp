#include <bits/stdc++.h>
using namespace std;

bool dfs(int pos, vector<int>& cards, vector<int>& order, vector<bool>& visited, int current_sum) {
    if (pos == cards.size()) {
        return true;
    }
    
    for (int i = 0; i < cards.size(); ++i) {
        if (!visited[i] && (current_sum % cards[i] == 0 || current_sum == 0)) {
            visited[i] = true;
            order[pos] = cards[i];
            if (dfs(pos + 1, cards, order, visited, current_sum + cards[i])) {
                return true;
            }
            visited[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }
        
        vector<int> order(n);
        vector<bool> visited(n, false);
        
        if (dfs(0, cards, order, visited, 0)) {
            for (int i = 0; i < n; ++i) {
                cout << order[i];
                if (i < n - 1) cout << " ";
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
