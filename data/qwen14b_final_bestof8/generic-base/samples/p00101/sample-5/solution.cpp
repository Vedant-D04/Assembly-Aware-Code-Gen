#include <iostream>
#include <string>
#include <sstream>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // Consume the newline after reading n

    while (n--) {
        std::string line;
        std::getline(std::cin, line);

        std::istringstream iss(line);
        std::ostringstream oss;
        std::string word;

        while (iss >> word) {
            if (word == "Hoshino") {
                oss << "Hoshina";
            } else {
                oss << word;
            }
            if (!(iss >> std::ws).eof()) { // Check if there's more input
                oss << ' ';
            }
        }

        std::cout << oss.str() << '\n';
    }

    return 0;
}
