#include <iostream>
using namespace std;

inline void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int x, y; cin >> x >> y;
    if (x < y) swap(x, y);
    while (y > 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    cout << x << '\n';
}
