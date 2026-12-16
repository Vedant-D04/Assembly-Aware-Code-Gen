#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> T[i];
    }

    int limit = 1 << k;
    for (int mask = 0; mask < limit; ++mask) {
        int subset = 0;
        std::vector<int> elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset |= (1 << T[j]);
                elements.push_back(T[j]);
            }
        }
        std::cout << subset << ": ";
        std::sort(elements.begin(), elements.end());
        for (size_t j = 0; j < elements.size(); ++j) {
            if (j > 0) std::cout << " ";
            std::cout << elements[j];
        }
        std::cout << "\n";
    }
    return 0;
}
