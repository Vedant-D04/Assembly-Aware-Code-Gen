#include <iostream>
#include <deque>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::deque<int> b;

    for (int i = 0; i < n; ++i) {
        int a;
        std::cin >> a;
        b.push_back(a);
    }

    // Reverse the deque to get the final sequence b
    std::reverse(b.begin(), b.end());

    // Output the sequence b
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << " ";
        std::cout << b[i];
    }
    std::cout << "\n";

    return 0;
}
