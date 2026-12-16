#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore(); // Consume the newline after reading n

    while (n--) {
        std::string line;
        std::getline(std::cin, line);

        size_t pos = line.find("Hoshino");
        while (pos != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        std::cout << line << '\n';
    }

    return 0;
}
