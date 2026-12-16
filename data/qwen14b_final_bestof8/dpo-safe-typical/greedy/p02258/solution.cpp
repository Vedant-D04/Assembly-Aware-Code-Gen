#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n < 2) {
        cout << "-1\n";
        return 0;
    }

    int R[n];
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int max_profit = -1;
    int min_price = R[0];

    for (int i = 1; i < n; ++i) {
        if (R[i] > min_price) {
            max_profit = max(max_profit, R[i] - min_price);
        }
        min_price = min(min_price, R[i]);
    }

    cout << max_profit << '\n';
    return 0;
}
