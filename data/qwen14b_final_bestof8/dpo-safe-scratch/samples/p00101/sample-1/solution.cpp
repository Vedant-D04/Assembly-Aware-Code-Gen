#include <iostream>
#include <string>
#include <sstream>

int main() {
    int n;
    std::cin >> n;
    std::cin.ignore(); // To ignore the newline character after reading n

    for (int i = 0; i < n; ++i) {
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
            oss << " ";
        }

        // Remove the trailing space
        std::string result = oss.str();
        if (!result.empty()) {
            result.pop_back();
        }

        std::cout << result << std::endl;
    }

    return 0;
}
