#include <bits/stdc++.h>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;
    
    int plan1 = price * hour;
    if (plan1 <= kotei) {
        cout << plan1 << '\n';
    } else {
        cout << kotei << '\n';
    }
}
