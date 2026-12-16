#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);

    int n;
    cin >> n;
    
    vector<int> prices(n);
    for (int i = 0; i < n; ++i) {
        cin >> prices[i];
    }

    int max_price = *max_element(prices.begin(), prices.end());
    int total = accumulate(prices.begin(), prices.end(), 0);

    // Apply discount by halving the max price using bit shift
    total -= (max_price >> 1);

    cout << total << '\n';

    return 0;
}
