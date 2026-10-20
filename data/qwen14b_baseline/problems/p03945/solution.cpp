#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    int n = S.size();
    int min_stones = n; // Initialize with the maximum possible value

    // Check the cost to make all stones black
    int black_cost = 0;
    for (char c : S) {
        if (c == 'W') {
            black_cost++;
        }
    }
    min_stones = std::min(min_stones, black_cost);

    // Check the cost to make all stones white
    int white_cost = 0;
    for (char c : S) {
        if (c == 'B') {
            white_cost++;
        }
    }
    min_stones = std::min(min_stones, white_cost);

    std::cout << min_stones << std::endl;
    return 0;
}
