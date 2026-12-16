#include <iostream>
using namespace std;

int main() {
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;
    
    if ((b - a > k) || (c - a > k) || (d - a > k) || (e - a > k) ||
        (c - b > k) || (d - b > k) || (e - b > k) ||
        (d - c > k) || (e - c > k) ||
        (e - d > k)) {
        cout << ":(" << endl;
    } else {
        cout << "Yay!" << endl;
    }
    
    return 0;
}
