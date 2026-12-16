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
    int sum = 0;
    int max_price = 0;
    
    for (int i = 0; i < n; ++i) {
        cin >> prices[i];
        sum += prices[i];
        if (prices[i] > max_price) {
            max_price = prices[i];
        }
    }
    
    cout << sum - (max_price >> 1) << '\n';
    
    return 0;
}
