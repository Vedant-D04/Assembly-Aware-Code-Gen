#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = 0;
    int total_price = 0;
    for(int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        max_price = max(max_price, price);
        total_price += price;
    }
    cout << total_price - max_price / 2 << '\n';
    return 0;
}
