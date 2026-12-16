#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        std::string text;
        std::getline(std::cin, text);

        // Split the text into words
        std::istringstream iss(text);
        std::vector<std::string> words;
        std::string word;
        while (iss >> word) {
            words.push_back(word);
        }

        // Replace all occurrences of "Hoshino" with "Hoshina"
        for (auto& w : words) {
            if (w == "Hoshino") {
                w = "Hoshina";
            }
        }

        // Join the words back into a string
        std::ostringstream oss;
        for (size_t i = 0; i < words.size(); ++i) {
            oss << words[i];
            if (i < words.size() - 1) {
                oss << " ";
            }
        }

        std::cout << oss.str() << std::endl;
    }

    return 0;
}
