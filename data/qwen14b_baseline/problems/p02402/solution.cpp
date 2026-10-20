#include <iostream>
#include <vector>
#include <limits>

int main() {
    int n;
    std::cin >> n;

    if (n == 0) {
        return 0; // No elements to process
    }

    std::vector<int> numbers(n);
    long long sum = 0;
    int min_value = std::numeric_limits<int>::max();
    int max_value = std::numeric_limits<int>::min();

    for (int i = 0; i < n; ++i) {
        std::cin >> numbers[i];
        sum += numbers[i];
        if (numbers[i] < min_value) {
            min_value = numbers[i];
        }
        if (numbers[i] > max_value) {
            max_value = numbers[i];
        }
    }

    std::cout << min_value << " " << max_value << " " << sum << std::endl;

    return 0;
}
