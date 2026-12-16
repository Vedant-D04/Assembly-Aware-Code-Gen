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
        int target;
        std::cin >> target;
        auto it = std::find(sequence.begin(), sequence.end(), target);
        if (it != sequence.end()) {
            sequence.erase(it);
            sequence.insert(sequence.begin(), *it);
        }
    }

    for (int num : sequence) {
        std::cout << num << std::endl;
    }

    return 0;
}
