#include <iostream>

int main() {
    int N;
    std::cin >> N;

    // Read edges (not needed for the solution)
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        std::cin >> x >> y;
    }

    // Determine the winner based on the parity of (N-1)
    if ((N - 1) % 2 == 0) {
        std::cout << "Bob" << std::endl;
    } else {
        std::cout << "Alice" << std::endl;
    }

    return 0;
}
