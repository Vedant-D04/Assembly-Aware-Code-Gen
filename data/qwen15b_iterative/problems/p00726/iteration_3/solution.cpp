#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

// Helper function to decompress a string
std::string decompress(const std::string& compressed, int position) {
    std::vector<std::pair<int, char>> stack;
    int count = 0;

    for (char ch : compressed) {
        if (ch == '(') {
            stack.emplace_back(count, ch);
            count = 0;
        } else if (isdigit(ch)) {
            count = count * 10 + (ch - '0');
        } else if (ch == ')') {
            while (!stack.empty() && stack.back().second != '(') {
                stack.pop_back();
            }
            if (!stack.empty()) {
                stack.pop_back(); // Remove the '('
                char repeatedChar = stack.back().second;
                for (int i = 0; i < count; ++i) {
                    stack.emplace_back(repeatedChar, repeatedChar);
                }
            }
        } else {
            stack.emplace_back(1, ch);
        }
    }

    while (!stack.empty()) {
        if (position >= stack.size()) {
            return "0";
        }
        --position;
        auto [repeatCount, repeatedChar] = stack.back();
        stack.pop_back();
        if (repeatCount > 1) {
            for (int i = 0; i < repeatCount; ++i) {
                stack.emplace_back(repeatCount, repeatedChar);
            }
        } else {
            stack.emplace_back(repeatCount, repeatedChar);
        }
    }

    return "";
}

int main() {
    std::string input;
    while (getline(std::cin, input)) {
        if (input[0] == '0' && input[1] == '0') {
            break;
        }
        size_t pos = input.find(' ');
        std::string compressed = input.substr(0, pos);
        int i = std::stoi(input.substr(pos + 1));
        std::cout << decompress(compressed, i - 1) << std::endl;
    }
    return 0;
}
