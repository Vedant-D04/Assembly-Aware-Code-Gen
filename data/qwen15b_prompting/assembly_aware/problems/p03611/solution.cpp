#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int max_count = 0;
    int current_sum = 0;
    int min_sum = 0;

    for (int num : a) {
        current_sum += num;
        if (current_sum > max_count) {
            max_count = current_sum;
        }
        if (current_sum < min_sum) {
            min_sum = current_sum;
        }
    }

    int result = max_count - min_sum + 1;
    std::cout << result << std::endl;

    return 0;
}
