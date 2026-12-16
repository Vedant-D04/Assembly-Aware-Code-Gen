#include <bits/stdc++.h>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;
    
    int total_fee = price * hour;
    if (total_fee <= kotei) {
        cout << total_fee << '\n';
    } else {
        cout << kotei << '\n';
    }
    
    return 0;
}
