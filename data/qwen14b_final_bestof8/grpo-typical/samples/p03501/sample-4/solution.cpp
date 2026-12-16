#include <bits/stdc++.h>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;

    int fee = price * hour;
    if (fee > kotei) {
        fee = kotei;
    }
    
    cout << fee << '\n';
}
