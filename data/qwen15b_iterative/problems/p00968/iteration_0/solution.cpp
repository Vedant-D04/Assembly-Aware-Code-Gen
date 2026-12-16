#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Function to compare two file names based on the specified rules
std::string compareFileNames(const std::string& fileName1, const std::string& fileName2) {
    // Helper function to extract and convert digit sequences to integers
    auto extractAndConvert = [](const std::string& str) -> int {
        int num = 0;
        bool isNegative = false;
        if (str[0] == '-') {
            isNegative = true;
            ++str;
        }
        while (!str.empty() && std::isdigit(str[0])) {
            num = num * 10 + (str[0] - '0');
            ++str;
        }
        return isNegative ? -num : num;
    };

    // Compare each pair of file names
    for (size_t i = 0; i < fileName1.size(); ++i) {
        if (i >= fileName2.size()) {
            return "-";
        }
        char c1 = fileName1[i];
        char c2 = fileName2[i];

        // Check if both characters are letters
        if (isalpha(c1) && isalpha(c2)) {
            if (c1 < c2) {
                return "+";
            } else if (c1 > c2) {
                return "-";
            }
        }

        // Check if both characters are digits
        if (isdigit(c1) && isdigit(c2)) {
            int num1 = extractAndConvert(fileName1.substr(i));
            int num2 = extractAndConvert(fileName2.substr(i));
            if (num1 < num2) {
                return "+";
            } else if (num1 > num2) {
                return "-";
            }
            i += std::to_string(num2).length();
        }

        // If one character is a letter and the other is a digit, the letter comes first
        if ((isalpha(c1) && !isdigit(c2)) || (!isalpha(c1) && isdigit(c2))) {
            return (isalpha(c1) ? "+" : "-");
        }
    }

    // If all characters are equal up to the length of the shorter string, the shorter string comes first
    return (fileName1.length() <= fileName2.length() ? "+" : "-");
}

int main() {
    size_t n;
    std::cin >> n;

    for (size_t i = 0; i < n; ++i) {
        std::string fileName;
        std::cin >> fileName;
        std::cout << compareFileNames(fileName, "file0") << std::endl;
    }

    return 0;
}
