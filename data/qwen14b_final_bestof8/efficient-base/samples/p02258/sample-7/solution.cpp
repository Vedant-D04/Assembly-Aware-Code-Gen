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
        int current_rate = rates[i];
        if (current_rate > min_rate) {
            max_profit = max(max_profit, current_rate - min_rate);
        }
        min_rate = min(min_rate, current_rate);
    }

    cout << max_profit << '\n';

    return 0;
}
