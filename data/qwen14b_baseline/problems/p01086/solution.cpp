#include <iostream>
#include <vector>
#include <string>

bool isShortPhrase(const std::vector<std::string>& words, int start) {
    int lengths[] = {5, 7, 5, 7, 7};
    int totalLength = 0;
    
    for (int i = 0; i < 5; ++i) {
        if (start + i >= words.size()) return false;
        totalLength += words[start + i].length();
        if (totalLength != lengths[i]) return false;
    }
    
    return true;
}

int findShortPhraseStart(const std::vector<std::string>& words) {
    for (int i = 0; i <= words.size() - 5; ++i) {
        if (isShortPhrase(words, i)) {
            return i + 1;
        }
    }
    return -1; // This should never happen as per the problem statement
}

int main() {
    int n;
    while (std::cin >> n && n != 0) {
        std::vector<std::string> words(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> words[i];
        }
        int result = findShortPhraseStart(words);
        std::cout << result << std::endl;
    }
    return 0;
}
