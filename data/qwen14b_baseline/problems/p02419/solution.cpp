#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>

int main() {
    std::string word;
    std::getline(std::cin, word);
    std::transform(word.begin(), word.end(), word.begin(), ::tolower);

    std::string line;
    int count = 0;
    while (std::getline(std::cin, line)) {
        if (line == "END_OF_TEXT") break;

        std::istringstream stream(line);
        std::string textWord;
        while (stream >> textWord) {
            std::transform(textWord.begin(), textWord.end(), textWord.begin(), ::tolower);
            if (textWord == word) {
                count++;
            }
        }
    }

    std::cout << count << std::endl;
    return 0;
}
