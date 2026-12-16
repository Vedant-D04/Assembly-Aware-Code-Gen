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
    for (int &price : prices) {
        cin >> price;
    }

    int max_price = *max_element(prices.begin(), prices.end());
    int total = accumulate(prices.begin(), prices.end(), 0);

    cout << total - max_price / 2 << '\n';

    return 0;
}
