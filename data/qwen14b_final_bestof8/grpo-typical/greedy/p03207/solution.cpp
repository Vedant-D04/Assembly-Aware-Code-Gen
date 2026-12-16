#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    vector<int> prices(n);
    int max_price = 0;
    int total_price = 0;
    
    for (int i = 0; i < n; ++i) {
        cin >> prices[i];
        total_price += prices[i];
        if (prices[i] > max_price) {
            max_price = prices[i];
        }
    }
    
    // Use bit shifting to divide by 2
    total_price -= max_price >> 1;
    cout << total_price << '\n';
    return 0;
}
