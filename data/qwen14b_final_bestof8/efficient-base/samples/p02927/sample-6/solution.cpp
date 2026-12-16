#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;
    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= D && d <= 99; d += 10) {
            int d1 = d / 10;
            int d0 = d % 10;
            if (d0 >= 2 && m == d1 * d0) {
                ++count;
            }
        }
    }
    cout << count << '\n';
    return 0;
}
