#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To consume the newline character after the integer input
    while (n--) {
        std::string line;
        std::getline(std::cin, line);
        size_t pos = line.find("Hoshino");
        while (pos != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }
        std::cout << line << std::endl;
    }
    return 0;
}
