#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, D;
    cin >> M >> D;

    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 10; d <= D; ++d) {
            int d1 = d % 10;
            int d10 = d / 10;
            if (d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                ++count;
            }
        }
    }

    cout << count << '\n';
    return 0;
}
