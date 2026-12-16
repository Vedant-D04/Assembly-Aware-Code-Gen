#include <iostream>
using namespace std;

int main() {
    int x, y; cin >> x >> y;
    if (x < y) swap(x, y);
    while (y > 0) {
        x -= y;
        if (x < y) swap(x, y);
    }
    cout << x << '\n';
}
