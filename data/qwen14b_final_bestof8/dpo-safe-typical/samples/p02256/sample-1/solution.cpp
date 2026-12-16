#include <iostream>
using namespace std;

int main() {
    int x, y; cin >> x >> y;
    if (x < y) { int t = x; x = y; y = t; }
    while (y > 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    cout << x << '\n';
}
