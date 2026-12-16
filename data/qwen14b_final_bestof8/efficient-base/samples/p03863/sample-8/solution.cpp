#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;

    int n = s.size();
    if (n % 2 == 0) {
        std::cout << "Second\n";
    } else {
        std::cout << "First\n";
    }

    return 0;
}
