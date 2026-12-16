#include <iostream>

int main() {
    int N, R;
    std::cin >> N >> R;
    if (N < 10) {
        R += 100 * (10 - N);
    }
    std::cout << R;
}
