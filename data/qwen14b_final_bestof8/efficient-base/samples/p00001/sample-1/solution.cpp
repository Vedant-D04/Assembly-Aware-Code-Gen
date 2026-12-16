#include <iostream>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int hills[10];
    for (int i = 0; i < 10; ++i) {
        std::cin >> hills[i];
    }

    std::sort(hills, hills + 10, std::greater<int>());

    std::cout << hills[0] << '\n';
    std::cout << hills[1] << '\n';
    std::cout << hills[2] << '\n';

    return 0;
}
