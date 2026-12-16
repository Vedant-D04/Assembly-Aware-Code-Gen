#include <iostream>

int main() {
    int N, R;
    std::cin >> N >> R;

    int innerRating;
    if (N >= 10) {
        innerRating = R;
    } else {
        int penalty = 100 * (10 - N);
        innerRating = R + penalty;
    }

    std::cout << innerRating << std::endl;
    return 0;
}
