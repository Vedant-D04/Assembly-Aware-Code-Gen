#include <iostream>
#include <sstream>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string text;
    std::getline(std::cin, text);

    std::istringstream stream(text);
    std::string word;
    std::unordered_map<std::string, int> frequencyMap;
    std::string maxFreqWord;
    std::string longestWord;
    int maxFrequency = 0;
    int maxLength = 0;

    while (stream >> word) {
        frequencyMap[word]++;
        if (frequencyMap[word] > maxFrequency) {
            maxFrequency = frequencyMap[word];
            maxFreqWord = word;
        }
        if (word.length() > maxLength) {
            maxLength = word.length();
            longestWord = word;
        }
    }

    std::cout << maxFreqWord << " " << longestWord << std::endl;

    return 0;
}
