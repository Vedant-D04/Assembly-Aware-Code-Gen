#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;
    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= min(99, m * 10); d += 11) {
            if (d / 10 >= 2 && d % 10 >= 2 && d / 10 == m / d % 10) {
                ++count;
            }
        }
    }
    cout << count << endl;
    return 0;
}
