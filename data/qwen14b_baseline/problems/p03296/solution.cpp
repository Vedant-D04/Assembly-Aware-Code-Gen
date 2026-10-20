#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    int spells = 0;
    for (int i = 1; i < N; ++i) {
        if (a[i] == a[i - 1]) {
            spells++;
            // Change the color of the current slime to any other color
            a[i] = N + 1; // Assuming N+1 is not a valid color
        }
    }

    std::cout << spells << std::endl;
    return 0;
}
