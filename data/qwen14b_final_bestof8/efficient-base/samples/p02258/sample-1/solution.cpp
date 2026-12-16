#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> rates(n);
    for (int i = 0; i < n; ++i) {
        cin >> rates[i];
    }

    int min_rate = rates[0];
    int max_profit = -1;

    for (int i = 1; i < n; ++i) {
        if (rates[i] < min_rate) {
            min_rate = rates[i];
        } else {
            max_profit = max(max_profit, rates[i] - min_rate);
        }
    }

    cout << max_profit << '\n';

    return 0;
}
