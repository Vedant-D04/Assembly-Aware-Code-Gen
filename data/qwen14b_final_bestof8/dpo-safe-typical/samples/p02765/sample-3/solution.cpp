#include <iostream>

int main() {
    int N, R;
    std::cin >> N >> R;

    int adjustment = 100 * std::max(0, 10 - N);
    int innerRating = R + adjustment;

    std::cout << innerRating << '\n';

    return 0;
}
