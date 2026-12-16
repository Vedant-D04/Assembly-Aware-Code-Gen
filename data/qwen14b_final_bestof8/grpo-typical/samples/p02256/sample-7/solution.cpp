#include <iostream>
using namespace std;

int main() {
    int x, y; cin >> x >> y;
    if (x < y) swap(x, y);
    while (y > 0) {
        int r;
        asm("cdq\n\t"
            "idivl %2\n\t"
            : "=d"(r)
            : "a"(x), "r"(y)
            : "cc");
        x = y;
        y = r;
    }
    cout << x << '\n';
}
