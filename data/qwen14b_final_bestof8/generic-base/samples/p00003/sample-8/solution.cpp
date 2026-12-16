#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int N;
    cin >> N;
    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;
        int x = max({a, b, c});
        int y, z;
        if (x == a) {
            y = b;
            z = c;
        } else if (x == b) {
            y = a;
            z = c;
        } else {
            y = a;
            z = b;
        }
        cout << ((x * x == y * y + z * z) ? "YES\n" : "NO\n");
    }
    return 0;
}
