#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    std::vector<int> unique_elements;
    if (n > 0) {
        unique_elements.push_back(a[0]);
        for (int i = 1; i < n; ++i) {
            if (a[i] != a[i - 1]) {
                unique_elements.push_back(a[i]);
            }
        }
    }

    for (size_t i = 0; i < unique_elements.size(); ++i) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << unique_elements[i];
    }
    std::cout << std::endl;

    return 0;
}
