#include <iostream>
using namespace std;

int main() {
    int x, y;
    cin >> x >> y;
    
    // Manually swap if x < y
    if (x < y) {
        int temp = x;
        x = y;
        y = temp;
    }
    
    while (y > 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    
    cout << x << '\n';
    return 0;
}
