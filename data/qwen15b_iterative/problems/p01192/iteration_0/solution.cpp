#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPayWithGreedy(vector<int>& coins, int target) {
    sort(coins.begin(), coins.end());
    for (int i = coins.size() - 1; i >= 0; --i) {
        while (target >= coins[i]) {
            target -= coins[i];
        }
        if (target == 0) return true;
    }
    return false;
}

bool canUseCubicNumbers(vector<int>& coins, int target) {
    vector<int> cubes;
    for (int i = 1; i <= target; ++i) {
        if (sqrt(i) * sqrt(i) * sqrt(i) == i) {
            cubes.push_back(i);
        }
    }
    sort(cubes.begin(), cubes.end());
    for (int i = cubes.size() - 1; i >= 0; --i) {
        while (target >= cubes[i]) {
            target -= cubes[i];
        }
        if (target == 0) return true;
    }
    return false;
}

void solve(int t, const vector<int>& coins) {
    bool canPay = canPayWithGreedy(coins, t);
    bool canUseCubic = canUseCubicNumbers(coins, t);
    if (!canPay) cout << "Cannot pay some amount" << endl;
    else if (!canUseCubic) cout << "Cannot use greedy algorithm" << endl;
    else cout << "OK" << endl;
}

int main() {
    int t;
    cin >> t;
    for (int i = 1; i <= t; ++i) {
        int n;
        cin >> n;
        vector<int> coins(n);
        for (int j = 0; j < n; ++j) {
            cin >> coins[j];
        }
        solve(i, coins);
    }
    return 0;
}
