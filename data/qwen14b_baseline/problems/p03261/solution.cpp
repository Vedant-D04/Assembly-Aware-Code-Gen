#include <iostream>
#include <unordered_set>
#include <string>

int main() {
    int N;
    std::cin >> N;
    
    std::unordered_set<std::string> words;
    std::string last_word;
    std::cin >> last_word;
    words.insert(last_word);
    
    for (int i = 1; i < N; ++i) {
        std::string current_word;
        std::cin >> current_word;
        
        // Check if the word has been used before
        if (words.find(current_word) != words.end()) {
            std::cout << "No" << std::endl;
            return 0;
        }
        
        // Check if the first character of the current word matches the last character of the last word
        if (current_word.front() != last_word.back()) {
            std::cout << "No" << std::endl;
            return 0;
        }
        
        // Update the last word and add the current word to the set
        last_word = current_word;
        words.insert(current_word);
    }
    
    std::cout << "Yes" << std::endl;
    return 0;
}
