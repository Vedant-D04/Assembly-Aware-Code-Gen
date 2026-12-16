#include <bits/stdc++.h>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;

    // Calculate the fee for Plan 1
    int plan1_fee = price * hour;

    // Determine the minimum fee
    int min_fee = (plan1_fee <= kotei) ? plan1_fee : kotei;

    // Output the result
    cout << min_fee << '\n';

    return 0;
}
