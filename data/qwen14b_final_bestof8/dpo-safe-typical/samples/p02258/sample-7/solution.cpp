#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    int minimum = INT_MAX;
    long long max_profit = LLONG_MIN;

    for (int i = 0; i < n; ++i) {
        int price;
        cin >> price;

        if (price < minimum) {
            minimum = price;
        } else {
            long long profit = price - minimum;
            if (profit > max_profit) {
                max_profit = profit;
            }
        }
    }

    cout << max(max_profit, -1) << '\n';
    return 0;
}
