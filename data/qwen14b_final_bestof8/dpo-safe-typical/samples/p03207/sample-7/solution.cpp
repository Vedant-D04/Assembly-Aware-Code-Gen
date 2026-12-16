#include <iostream>
#include <vector>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = -1073741824; // Equivalent to INT_MIN
    int total = 0;
    for(int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        if(price > max_price) max_price = price;
        total += price;
    }
    cout << total - max_price / 2 << '\n';
    return 0;
}
