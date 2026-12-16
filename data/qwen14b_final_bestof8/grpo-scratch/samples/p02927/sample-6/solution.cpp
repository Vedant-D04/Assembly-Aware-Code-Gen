#include <iostream>
using namespace std;

int main() {
    int M, D;
    cin >> M >> D;

    int productDays = 0;

    for (int m = 1; m <= M; ++m) {
        for (int d = 10; d <= D; ++d) {
            int d10 = d / 10;
            int d1 = d % 10;
            if (d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                ++productDays;
            }
        }
    }

    cout << productDays << endl;

    return 0;
}
