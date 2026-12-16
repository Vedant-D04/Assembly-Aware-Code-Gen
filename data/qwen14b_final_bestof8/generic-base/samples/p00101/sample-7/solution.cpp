#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // Ignore the newline character after the number of datasets

    while (n--) {
        std::string text;
        std::getline(std::cin, text);

        for (size_t i = 0; i < text.length(); ++i) {
            if (text.substr(i, 7) == "Hoshino") {
                text.replace(i, 7, "Hoshina");
                i += 6; // Move the index forward to skip the replaced text
            }
        }

        std::cout << text << '\n';
    }

    return 0;
}
