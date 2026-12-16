#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int n;
    std::string line;
    
    std::cin >> n;
    std::cin.ignore(); // Ignore the newline character after the number of datasets

    while (n--) {
        std::getline(std::cin, line);
        std::replace(line.begin(), line.end(), "Hoshino", "Hoshina");
        std::cout << line << '\n';
    }

    return 0;
}
