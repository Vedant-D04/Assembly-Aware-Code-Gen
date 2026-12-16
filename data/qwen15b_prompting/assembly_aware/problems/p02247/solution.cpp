#include <iostream>
#include <vector>

// Function to perform naive string search
std::vector<int> naiveSearch(const std::string& text, const std::string& pattern) {
    std::vector<int> positions;
    int n = text.length();
    int m = pattern.length();

    // Check if the pattern is longer than the text
    if (m > n) return positions;

    // Iterate through the text
    for (int i = 0; i <= n - m; ++i) {
        bool match = true;
        // Compare each character of the pattern with the corresponding character in the text
        for (int j = 0; j < m; ++j) {
            if (text[i + j] != pattern[j]) {
                match = false;
                break;
            }
        }
        // If there's a match, add the starting index to the result vector
        if (match) {
            positions.push_back(i);
        }
    }

    return positions;
}

// Main function
int main() {
    std::string text, pattern;
    std::cin >> text >> pattern;

    std::vector<int> positions = naiveSearch(text, pattern);

    // Print the results
    for (int pos : positions) {
        std::cout << pos << " ";
    }
    std::cout << std::endl;

    return 0;
}
