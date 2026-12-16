#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To ignore the newline character after reading n

    std::vector<std::string> results;
    for (int i = 0; i < n; ++i) {
        std::string line;
        std::getline(std::cin, line);

        size_t pos = line.find("Hoshino");
        while (pos != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        results.push_back(line);
    }

    for (const auto& result : results) {
        std::cout << result << std::endl;
    }

    return 0;
}
