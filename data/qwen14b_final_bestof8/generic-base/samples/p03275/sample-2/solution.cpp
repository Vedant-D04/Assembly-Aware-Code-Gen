#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    std::vector<int> medians;
    medians.reserve((N * (N + 1)) / 2);

    for (int l = 0; l < N; ++l) {
        std::vector<int> window;
        window.reserve(N);
        for (int r = l; r < N; ++r) {
            window.push_back(a[r]);
            std::nth_element(window.begin(), window.begin() + window.size() / 2, window.end());
            medians.push_back(window[window.size() / 2]);
        }
    }

    std::nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    std::cout << medians[medians.size() / 2] << std::endl;

    return 0;
}
