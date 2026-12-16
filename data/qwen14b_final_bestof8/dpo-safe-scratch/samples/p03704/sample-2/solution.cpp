#include <iostream>
#include <vector>

using namespace std;

int rev(int x) {
    int r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

int main() {
    int D;
    cin >> D;
    int count = 0;
    for (int i = 1; i <= 1e9 - D; ++i) {
        if (rev(i) == i + D) {
            count++;
        }
    }
    cout << count;
}
