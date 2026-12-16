#include <bits/stdc++.h>
using namespace std;

int price, hour, kotei;

int main() {
    cin >> price >> hour >> kotei;
    
    cout << min(price * hour, kotei) << '\n';
}
