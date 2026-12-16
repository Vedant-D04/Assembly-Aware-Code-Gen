#include <iostream>
#include <vector>
#include <string>

int main() {
    int n;
    std::string line, search = "Hoshino", replace = "Hoshina";

    std::cin >> n;
    std::cin.ignore(); // Ignore the newline left in the buffer after reading the integer

    while (n--) {
        std::getline(std::cin, line);

        size_t pos = line.find(search);
        while (pos != std::string::npos) {
            line.replace(pos, search.size(), replace);
            pos = line.find(search, pos + replace.size());
        }

        std::cout << line << '\n';
    }

    return 0;
}
