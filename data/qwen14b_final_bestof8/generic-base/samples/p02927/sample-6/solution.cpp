#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;
    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= D && d <= 99; d += 10) {
            if ((d / 10) * (d % 10) == m) {
                ++count;
            }
        }
    }
    cout << count << endl;
    return 0;
}
