#include <iostream>

int main() {
    int N;
    std::cin >> N;

    int reversed = (N % 10) * 100 + ((N / 10) % 10) * 10 + N / 100;

    if (N == reversed) {
        std::cout << "Yes";
    } else {
        std::cout << "No";
    }

    return 0;
}
