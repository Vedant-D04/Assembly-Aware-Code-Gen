#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Function to compare two file names based on the specified rules
std::string compareFileNames(const std::string& fileName1, const std::string& fileName2) {
    int len1 = fileName1.length();
    int len2 = fileName2.length();

    // Compare letter items
    for (int i = 0; i < std::min(len1, len2); ++i) {
        char c1 = fileName1[i];
        char c2 = fileName2[i];

        if (c1 != c2) {
            return c1 < c2 ? "+" : "-";
        }
    }

    // If all letter items are the same, compare number items
    if (len1 == len2) {
        int num1 = 0;
        int num2 = 0;

        int i = 0;
        while (i < len1 && isdigit(fileName1[i])) {
            num1 = num1 * 10 + (fileName1[i] - '0');
            ++i;
        }

        while (i < len2 && isdigit(fileName2[i])) {
            num2 = num2 * 10 + (fileName2[i] - '0');
            ++i;
        }

        if (num1 < num2) {
            return "+";
        } else if (num1 > num2) {
            return "-";
        }
    }

    // If all items are the same, the shorter string comes first
    return len1 < len2 ? "+" : "-";
}

int main() {
    int n;
    std::cin >> n;

    std::vector<std::string> fileNames(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> fileNames[i];
    }

    for (const auto& fileName : fileNames) {
        std::cout << compareFileNames(fileName, fileNames[0]) << std::endl;
    }

    return 0;
}
