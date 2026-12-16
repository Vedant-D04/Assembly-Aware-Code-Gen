#include <iostream>

int main() {
    int M, D;
    std::cin >> M >> D;

    int count = 0;
    for (int m = 1; m <= M; ++m) {
        for (int d = 22; d <= D && d < 100; d += 10) {
            if (m == (d / 10) * (d % 10)) {
                ++count;
            }
        }
    }

    std::cout << count << std::endl;
    return 0;
}
