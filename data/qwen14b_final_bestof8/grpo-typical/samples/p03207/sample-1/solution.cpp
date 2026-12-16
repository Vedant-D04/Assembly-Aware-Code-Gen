#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    cin.tie(0);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    int max_price = 0;
    int total = 0;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        total += x;
        if(x > max_price) {
            max_price = x;
        }
    }
    cout << total - max_price / 2 << '\n';
    return 0;
}
