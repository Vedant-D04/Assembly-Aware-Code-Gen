#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // Consume the newline after reading n

    std::vector<std::string> results(n);
    for (int i = 0; i < n; ++i) {
        std::string line;
        std::getline(std::cin, line);

        size_t pos = line.find("Hoshino");
        while (pos != std::string::npos) {
            line.replace(pos, 7, "Hoshina");
            pos = line.find("Hoshino", pos + 7);
        }

        results[i] = line;
    }

    for (const auto& result : results) {
        std::cout << result << '\n';
    }

    return 0;
}
