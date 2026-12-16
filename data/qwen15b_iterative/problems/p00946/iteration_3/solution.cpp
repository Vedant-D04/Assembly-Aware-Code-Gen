#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> sequence[i];
    }

    for (int i = 0; i < m; ++i) {
        int index;
        std::cin >> index;
        // Move the element at index to the front
        std::rotate(sequence.begin(), sequence.begin() + index - 1, sequence.begin() + index);
    }

    for (int num : sequence) {
        std::cout << num << std::endl;
    }

    return 0;
}
