#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    while (std::cin >> n >> m && !(n == 0 && m == 0)) {
        // Convert M from base N to decimal
        long long dec_m = 0;
        for (char c : std::to_string(m)) {
            if (c >= 'A') dec_m = dec_m * n + c - 'A' + 10;
            else dec_m = dec_m * n + c - '0';
        }

        // Count trailing zeros in M! in base N
        int count = 0;
        for (int i = n; i <= dec_m; i *= n) {
            count += dec_m / i;
        }
        std::cout << count << '\n';
    }
}
