#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, a, b;
    while (std::cin >> n >> a >> b) {
        if (n == 0 && a == 0 && b == 0) break;

        // Ensure a <= b
        if (a > b) std::swap(a, b);

        // Calculate the Frobenius number
        int frobenius_number = a * b - a - b;
        if (frobenius_number >= n) {
            std::cout << n << '\n';
            continue;
        }

        // Count numbers that cannot be represented
        int count = 0;
        for (int i = 1; i <= n; ++i) {
            bool can_be_represented = false;
            for (int j = 0; j * a <= i; ++j) {
                if ((i - j * a) % b == 0) {
                    can_be_represented = true;
                    break;
                }
            }
            if (!can_be_represented) {
                ++count;
            }
        }
        std::cout << count << '\n';
    }

    return 0;
}
