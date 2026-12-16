#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        std::string text;
        std::getline(std::cin, text);

        // Replace all occurrences of "Hoshino" with "Hoshina"
        auto pos = text.find("Hoshino");
        while (pos != std::string::npos) {
            text.replace(pos, 6, "Hoshina");
            pos = text.find("Hoshino", pos + 6);
        }

        std::cout << text << std::endl;
    }

    return 0;
}
