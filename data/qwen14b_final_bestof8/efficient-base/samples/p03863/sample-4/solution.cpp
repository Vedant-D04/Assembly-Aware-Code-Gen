#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;

    int n = s.size();
    if (n % 2 == 1) {
        std::cout << "First\n";
    } else {
        std::cout << "Second\n";
    }

    return 0;
}
