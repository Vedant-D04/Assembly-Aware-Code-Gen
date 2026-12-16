#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    while (m--) {
        int e;
        std::cin >> e;
        
        // Find the index of e in the sequence
        auto it = std::find(sequence.begin(), sequence.end(), e);
        
        if (it != sequence.end()) {
            // Move the element to the front
            sequence.erase(it);
            sequence.insert(sequence.begin(), e);
        }
    }

    for (int num : sequence) {
        std::cout << num << '\n';
    }

    return 0;
}
