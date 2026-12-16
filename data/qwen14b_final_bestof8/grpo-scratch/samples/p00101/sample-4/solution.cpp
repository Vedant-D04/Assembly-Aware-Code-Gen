#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To ignore the newline character after reading n

    std::vector<std::string> results;
    for (int i = 0; i < n; ++i) {
        std::string text;
        std::getline(std::cin, text);

        // Replace "Hoshino" with "Hoshina"
        size_t pos = text.find("Hoshino");
        while (pos != std::string::npos) {
            text.replace(pos, 7, "Hoshina");
            pos = text.find("Hoshino", pos + 7);
        }

        results.push_back(text);
    }

    // Output the results
    for (const auto& result : results) {
        std::cout << result << std::endl;
    }

    return 0;
}
