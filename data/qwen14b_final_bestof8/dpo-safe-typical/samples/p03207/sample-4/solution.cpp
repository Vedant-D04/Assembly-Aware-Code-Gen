#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n, x, max_price = 0, total_price = 0;
    cin >> n;
    while (n--) {
        cin >> x;
        total_price += x;
        if (x > max_price) max_price = x;
    }
    cout << total_price - max_price / 2 << '\n';
    return 0;
}
