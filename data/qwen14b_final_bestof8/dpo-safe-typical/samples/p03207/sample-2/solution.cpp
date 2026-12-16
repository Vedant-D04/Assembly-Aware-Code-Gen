#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = 0;
    int total_cost = 0;
    for(int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        total_cost += x;
        if(x > max_price) {
            max_price = x;
        }
    }
    // Inline calculation: Subtract half of the max_price from total_cost
    total_cost -= max_price / 2;
    cout << total_cost << '\n';
    return 0;
}
