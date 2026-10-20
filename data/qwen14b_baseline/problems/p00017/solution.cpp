#include <iostream>
#include <string>
#include <vector>
#include <sstream>

bool containsKeyword(const std::string& text) {
    return text.find("the") != std::string::npos || 
           text.find("this") != std::string::npos || 
           text.find("that") != std::string::npos;
}

std::string decodeCaesarCipher(const std::string& text, int shift) {
    std::string decoded;
    for (char c : text) {
        if (c >= 'a' && c <= 'z') {
            char shifted = ((c - 'a' - shift + 26) % 26) + 'a';
            decoded += shifted;
        } else {
            decoded += c;
        }
    }
    return decoded;
}

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        for (int shift = 1; shift < 26; ++shift) {
            std::string decoded = decodeCaesarCipher(line, shift);
            if (containsKeyword(decoded)) {
                std::cout << decoded << std::endl;
                break;
            }
        }
    }
    return 0;
}
