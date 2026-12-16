#include <iostream>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = 0;
    int total_sum = 0;
    for(int i = 0; i < n; ++i) {
        int price;
        cin >> price;
        total_sum += price;
        if(price > max_price) {
            max_price = price;
        }
    }
    total_sum -= max_price / 2;
    cout << total_sum << '\n';
    return 0;
}
