#include <bits/stdc++.h>
using namespace std;

int price, hour, kotei;

int main() {
    cin >> price >> hour >> kotei;
    
    int fee = price * hour;
    if (fee > kotei) {
        fee = kotei;
    }
    
    cout << fee << '\n';
}
