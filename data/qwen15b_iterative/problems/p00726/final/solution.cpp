#include <iostream>
#include <string>
#include <stack>

std::string decompress(const std::string& compressed, int position) {
    std::stack<char> stack;
    int count = 0;

    for (char ch : compressed) {
        if (ch == '(') {
            stack.push(ch);
            count = 0;
        } else if (isdigit(ch)) {
            count = count * 10 + (ch - '0');
        } else if (ch == ')') {
            while (!stack.empty() && stack.top() != '(') {
                stack.pop();
            }
            if (!stack.empty()) {
                stack.pop(); // Remove the '('
                char repeatedChar = stack.top();
                for (int i = 0; i < count; ++i) {
                    stack.push(repeatedChar);
                }
            }
        } else {
            stack.push(ch);
        }
    }

    while (!stack.empty()) {
        if (position >= stack.size()) {
            return "0";
        }
        --position;
        char topChar = stack.top();
        stack.pop();
        if (topChar == '(' || topChar == ')') {
            continue;
        }
        if (count > 1) {
            for (int i = 0; i < count; ++i) {
                stack.push(topChar);
            }
        } else {
            stack.push(topChar);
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
