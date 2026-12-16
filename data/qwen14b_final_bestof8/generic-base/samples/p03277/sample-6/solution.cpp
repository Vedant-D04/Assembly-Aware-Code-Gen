#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    std::vector<int> medians;
    std::multiset<int> window;

    for (int l = 0; l < N; ++l) {
        window.insert(a[l]);
        int size = 1;
        for (int r = l + 1; r < N; ++r) {
            window.insert(a[r]);
            ++size;
            if (size % 2 == 1) {
                auto it = window.begin();
                std::advance(it, size / 2);
                medians.push_back(*it);
            } else {
                auto it1 = window.begin();
                std::advance(it1, size / 2 - 1);
                auto it2 = it1;
                ++it2;
                medians.push_back((*it1 + *it2) / 2);
            }
        }
        // Add the single element case
        medians.push_back(a[l]);
    }

    std::sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];
    std::cout << median_of_medians << std::endl;

    return 0;
}
