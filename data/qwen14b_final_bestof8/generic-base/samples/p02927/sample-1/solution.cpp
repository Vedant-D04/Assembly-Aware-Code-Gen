#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;
    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 10; d <= D && d < 100; ++d) {
            int d1 = d / 10;
            int d0 = d % 10;
            if (d1 >= 2 && d0 >= 2 && d1 * d0 == m) {
                ++count;
            }
        }
    }
    cout << count;
}
