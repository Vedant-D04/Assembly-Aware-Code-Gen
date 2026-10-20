#include <iostream>
#include <tuple>
#include <cmath>

std::tuple<long long, long long, long long> extended_gcd(long long a, long long b) {
    if (b == 0) {
        return {a, 1, 0};
    }
    auto [gcd, x1, y1] = extended_gcd(b, a % b);
    long long x = y1;
    long long y = x1 - (a / b) * y1;
    return {gcd, x, y};
}

int main() {
    long long a, b;
    std::cin >> a >> b;
    
    auto [gcd, x, y] = extended_gcd(a, b);
    
    // Find the solution with minimal |x| + |y| and x <= y
    long long best_x = x, best_y = y;
    long long min_sum = std::abs(x) + std::abs(y);
    
    // Check other possible solutions
    while (true) {
        long long new_x = x + b / gcd;
        long long new_y = y - a / gcd;
        if (std::abs(new_x) + std::abs(new_y) >= min_sum) break;
        if (new_x <= new_y || (std::abs(new_x) + std::abs(new_y) == min_sum && new_x <= best_x)) {
            best_x = new_x;
            best_y = new_y;
            min_sum = std::abs(new_x) + std::abs(new_y);
        }
        x = new_x;
        y = new_y;
    }
    
    std::cout << best_x << " " << best_y << std::endl;
    return 0;
}
