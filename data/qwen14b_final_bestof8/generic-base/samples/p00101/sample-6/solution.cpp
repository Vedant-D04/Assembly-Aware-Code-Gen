#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore();

    while (n--) {
        std::string line;
        std::getline(std::cin, line);

        size_t pos = 0;
        while ((pos = line.find("Hoshino", pos)) != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos += 7;
        }

        std::cout << line << '\n';
    }

    return 0;
}
