#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore(); // Consume the newline character after reading n

    while (n--) {
        std::string line;
        std::getline(std::cin, line);

        for (size_t pos = line.find("Hoshino"); pos != std::string::npos; pos = line.find("Hoshino", pos + 1)) {
            line.replace(pos, 7, "Hoshina");
        }

        std::cout << line << '\n';
    }

    return 0;
}
