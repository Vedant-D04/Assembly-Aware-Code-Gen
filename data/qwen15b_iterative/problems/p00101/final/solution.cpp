#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        std::string text;
        std::getline(std::cin, text);

        size_t pos = 0;
        while ((pos = text.find("Hoshino", pos)) != std::string::npos) {
            text.replace(pos, 6, "Hoshina");
            pos += 6; // Move past the replaced part
        }

        std::cout << text << std::endl;
    }

    return 0;
}
