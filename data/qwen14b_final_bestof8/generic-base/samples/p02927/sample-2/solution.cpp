#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;
    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= min(99, D); ++d) {
            int d10 = d / 10;
            int d1 = d % 10;
            if (d10 >= 2 && d1 >= 2 && d10 * d1 == m) {
                ++count;
            }
        }
    }
    cout << count << endl;
    return 0;
}
