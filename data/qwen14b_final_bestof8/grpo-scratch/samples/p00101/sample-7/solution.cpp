#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To consume the newline character after reading n

    while (n--) {
        std::string line;
        std::getline(std::cin, line);

        // Replace all occurrences of "Hoshino" with "Hoshina"
        size_t pos = line.find("Hoshino");
        while (pos != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        std::cout << line << std::endl;
    }

    return 0;
}
