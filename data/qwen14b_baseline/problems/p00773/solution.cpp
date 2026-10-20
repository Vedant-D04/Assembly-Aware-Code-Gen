#include <iostream>
#include <cmath>

int main() {
    int x, y, s;
    while (std::cin >> x >> y >> s) {
        if (x == 0 && y == 0 && s == 0) break;
        
        double max_after_tax = 0;
        for (int p1 = 1; p1 <= s - 1; ++p1) {
            int p2 = s - p1;
            double after_tax_p1 = std::round(p1 * (100 + y) / 100.0);
            double after_tax_p2 = std::round(p2 * (100 + y) / 100.0);
            max_after_tax = std::max(max_after_tax, after_tax_p1 + after_tax_p2);
        }
        std::cout << static_cast<int>(max_after_tax) << std::endl;
    }
    return 0;
}
