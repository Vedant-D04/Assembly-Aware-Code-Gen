#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    
    int n;
    cin >> n;
    
    int max_price = 0;
    int total_price = 0;
    
    for (int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        if (price > max_price) {
            max_price = price;
        }
        total_price += price;
    }
    
    // Use right shift instead of division by 2
    int discounted_price = total_price - (max_price >> 1);
    
    cout << discounted_price << '\n';
    return 0;
}
