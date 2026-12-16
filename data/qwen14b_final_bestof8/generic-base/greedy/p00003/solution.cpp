#include <iostream>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        int max_side = std::max({a, b, c});
        int sum_of_squares = a * a + b * b + c * c - max_side * max_side;
        std::cout << (sum_of_squares == max_side * max_side ? "YES\n" : "NO\n");
    }
    return 0;
}
