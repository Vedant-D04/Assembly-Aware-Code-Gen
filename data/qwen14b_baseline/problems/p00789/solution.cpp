#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> squares;
    for (int i = 1; i * i <= 289; ++i) {
        squares.push_back(i * i);
    }

    vector<vector<int>> dp(300, vector<int>(squares.size(), 0));

    for (int i = 0; i < squares.size(); ++i) {
        dp[0][i] = 1; // There's one way to make 0 with any coin: use no coins.
    }

    for (int amount = 1; amount < 300; ++amount) {
        for (int i = 0; i < squares.size(); ++i) {
            if (amount >= squares[i]) {
                dp[amount][i] = dp[amount - squares[i]][i] + (i > 0 ? dp[amount][i - 1] : 0);
            } else {
                dp[amount][i] = (i > 0 ? dp[amount][i - 1] : 0);
            }
        }
    }

    int amount;
    while (cin >> amount && amount != 0) {
        cout << dp[amount].back() << endl;
    }

    return 0;
}
