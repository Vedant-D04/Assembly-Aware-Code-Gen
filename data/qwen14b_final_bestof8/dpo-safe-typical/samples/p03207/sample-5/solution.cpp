#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    int max_price = 0;
    int total_price = 0;
    
    for(int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        total_price += price;
        if(price > max_price) {
            max_price = price;
        }
    }
    
    cout << total_price - max_price / 2 << '\n';
    return 0;
}
