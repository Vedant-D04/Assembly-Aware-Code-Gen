#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    int max_price = 0;
    int total = 0;
    for(int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        total += x;
        if(x > max_price) max_price = x;
    }
    cout << total - max_price / 2 << '\n';
    return 0;
}
