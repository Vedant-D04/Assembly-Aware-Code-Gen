#include <iostream>
#include <algorithm>
using namespace std;

bool isRightTriangle(int a, int b, int c) {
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
    return x * x == y * y + z * z;
}

int main() {
    int N;
    cin >> N;
    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (isRightTriangle(a, b, c)) {
            cout << "YES" << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    return 0;
}
