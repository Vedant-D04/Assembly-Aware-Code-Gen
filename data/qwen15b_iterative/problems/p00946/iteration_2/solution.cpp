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
        // Remove the element at index and insert it at the beginning
        sequence.erase(std::remove(sequence.begin() + index - 1, sequence.end(), sequence[index]), sequence.end());
        sequence.insert(sequence.begin(), sequence[index]);
    }

    for (int num : sequence) {
        std::cout << num << std::endl;
    }

    return 0;
}
