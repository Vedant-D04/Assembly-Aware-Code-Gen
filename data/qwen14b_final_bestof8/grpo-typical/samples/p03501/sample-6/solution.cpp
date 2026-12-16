#include <iostream>
using namespace std;

int main() {
    int price, hour, kotei;
    cin >> price >> hour >> kotei;
    
    int fee_plan1 = price * hour;
    int min_fee = (fee_plan1 <= kotei) ? fee_plan1 : kotei;
    
    cout << min_fee << '\n';
}
