#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To ignore the newline character after reading n

    while(n--) {
        std::string text;
        std::getline(std::cin, text);

        // Replace "Hoshino" with "Hoshina"
        size_t pos = text.find("Hoshino");
        while(pos != std::string::npos) {
            text.replace(pos, 7, "Hoshina");
            pos = text.find("Hoshino", pos + 7);
        }

        std::cout << text << std::endl;
    }

    return 0;
}
