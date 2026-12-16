#include <bits/stdc++.h>
using namespace std;

int price, hour, kotei;

int main() {
    cin >> price >> hour >> kotei;

    // Calculate price * hour only once
    int total_price = price * hour;

    // Compare and output the minimum fee
    if (total_price < kotei) {
        cout << total_price << '\n';
    } else {
        cout << kotei << '\n';
    }

    return 0;
}
