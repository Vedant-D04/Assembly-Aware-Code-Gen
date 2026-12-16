#include <iostream>
#include <string>
#include <cmath>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n, m;
    while (std::cin >> n >> m) {
        if (n == 0 && m == 0) break;

        std::string str_m;
        std::cin >> str_m;

        long long num_m = 0;
        for (char c : str_m) {
            if (c >= 'A') num_m = num_m * n + (c - 'A' + 10);
            else num_m = num_m * n + (c - '0');
        }

        int trailing_zeros = 0;
        for (long long i = n; num_m / i > 0; i *= n) {
            trailing_zeros += num_m / i;
        }

        std::cout << trailing_zeros << '\n';
    }

    return 0;
}
