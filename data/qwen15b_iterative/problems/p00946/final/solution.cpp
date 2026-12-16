#include <iostream>
#include <vector>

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
        int temp = sequence[index - 1];
        for (int j = index - 1; j > 0; --j) {
            sequence[j] = sequence[j - 1];
        }
        sequence[0] = temp;
    }

    for (int num : sequence) {
        std::cout << num << std::endl;
    }

    return 0;
}
