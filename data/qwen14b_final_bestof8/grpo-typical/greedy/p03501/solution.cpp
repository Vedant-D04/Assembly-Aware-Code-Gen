#include <bits/stdc++.h>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;
    
    int plan1 = price * hour;
    int min_fee = (plan1 < kotei) ? plan1 : kotei;
    
    cout << min_fee << '\n';
}
