#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    int R[n];
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int max_profit = -2000000000;
    int min_value = R[0];
    
    for (int i = 1; i < n; ++i) {
        max_profit = max(max_profit, R[i] - min_value);
        min_value = min(min_value, R[i]);
    }

    cout << max_profit << '\n';
    return 0;
}
