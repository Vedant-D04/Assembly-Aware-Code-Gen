#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int w, n;
    std::cin >> w >> n;

    // Initialize the vertical lines with numbers 1 to w
    std::vector<int> vertical_lines(w);
    for (int i = 0; i < w; ++i) {
        vertical_lines[i] = i + 1;
    }

    // Read the horizontal lines and swap the corresponding vertical lines
    for (int i = 0; i < n; ++i) {
        int a, b;
        char comma;
        std::cin >> a >> comma >> b;
        std::swap(vertical_lines[a - 1], vertical_lines[b - 1]);
    }

    // Output the final state of the Amidakuji
    for (int i = 0; i < w; ++i) {
        std::cout << vertical_lines[i];
        if (i < w - 1) {
            std::cout << "\n";
        }
    }

    return 0;
}
