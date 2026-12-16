#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canConquer(const vector<int>& played, int card) {
    int sum = accumulate(played.begin(), played.end(), 0);
    return sum % card == 0;
}

void solve(vector<int>& cards) {
    sort(cards.begin(), cards.end());
    vector<vector<int>> dp(cards.size() + 1, vector<int>(cards.size() + 1));
    
    for (int i = 1; i <= cards.size(); ++i) {
        for (int j = 1; j <= cards.size(); ++j) {
            if (canConquer(dp[i - 1], cards[j])) {
                dp[i][j] = max(dp[i - 1][j], dp[i - 1][i - 1] + cards[j]);
            } else {
                dp[i][j] = dp[i - 1][j];
            }
        }
    }
    
    if (dp[cards.size()][cards.size()] == cards.size()) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
}

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;
        
        vector<int> cards(n);
        for (int i = 0; i < n; ++i) {
            cin >> cards[i];
        }
        
        solve(cards);
    }
    
    return 0;
}
