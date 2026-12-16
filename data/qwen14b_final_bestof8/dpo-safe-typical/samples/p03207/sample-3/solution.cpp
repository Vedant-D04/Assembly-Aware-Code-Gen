#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    
    int n;
    cin >> n;
    
    int max_price = 0;
    int total = 0;
    
    for(int i = 0; i < n; i++) {
        int price;
        cin >> price;
        if(price > max_price) {
            total += max_price / 2;
            max_price = price;
        } else {
            total += price;
        }
    }
    
    total += max_price / 2;
    cout << total << '\n';
    
    return 0;
}
