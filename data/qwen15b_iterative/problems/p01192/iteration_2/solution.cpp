#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

// Function to check if a number is a perfect cube
bool isPerfectCube(int num) {
    double root = round(pow(num, 1.0 / 3));
    return root * root * root == num;
}

// Function to determine if it's possible to pay a certain amount using the given coins
bool canPayWithCoins(const vector<int>& coins, int target) {
    // Sort the coins in descending order
    sort(coins.rbegin(), coins.rend());

    // Iterate through the sorted coins
    for (int coin : coins) {
        // Check if the current coin can cover the remaining target
        if (target % coin == 0) {
            target /= coin;
        } else {
            // If not, try the next coin
            continue;
        }

        // If we've covered the entire target, return true
        if (target == 0) {
            return true;
        }
    }

    // If we couldn't cover the target, return false
    return false;
}

// Main function to handle multiple test cases
int main() {
    int t;
    cin >> t;

    for (int i = 1; i <= t; ++i) {
        int n;
        cin >> n;
        vector<int> coins(n);

        // Read the coin values
        for (int j = 0; j < n; ++j) {
            cin >> coins[j];
        }

        // Determine if it's possible to pay the target amount
        if (canPayWithCoins(coins, 40)) {
            cout << "OK" << endl;
        } else {
            cout << "Cannot pay some amount" << endl;
        }
    }

    return 0;
}
