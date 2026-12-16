#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = -1073741824; // INT_MIN
    int total_price = 0;
    
    for(int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        max_price = max(max_price, price);
        total_price += price;
    }
    
    // Apply discount by subtracting half of the max_price
    total_price -= max_price >> 1; // Equivalent to max_price / 2
    
    cout << total_price << '\n';
    return 0;
}
