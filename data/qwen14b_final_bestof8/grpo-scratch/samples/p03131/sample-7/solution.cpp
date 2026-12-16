#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    if (B <= A) {
        // If B <= A, it's always better to just hit the pocket
        std::cout << K + 1 << std::endl;
    } else {
        // Calculate the number of exchanges needed
        long long exchanges = K / (A + 1);
        long long remaining_operations = K % (A + 1);

        // Calculate the maximum number of biscuits
        long long biscuits = remaining_operations + 1 + (exchanges * (B - A));
        std::cout << biscuits << std::endl;
    }

    return 0;
}
