#include <iostream>
#include <string>
#include <stack>
#include <cctype>

std::string expand(const std::string& compressed) {
    std::stack<int> counts;
    std::stack<std::string> sequences;
    std::string currentSequence;
    int currentCount = 0;

    for (size_t i = 0; i < compressed.length(); ++i) {
        char c = compressed[i];
        if (std::isdigit(c)) {
            currentCount = currentCount * 10 + (c - '0');
        } else if (c == '(') {
            sequences.push(currentSequence);
            counts.push(currentCount);
            currentSequence.clear();
            currentCount = 0;
        } else if (c == ')') {
            std::string repeated = sequences.top() + std::string(currentCount, currentSequence);
            sequences.pop();
            currentCount = counts.top();
            counts.pop();
            currentSequence = repeated;
        } else {
            currentSequence += c;
        }
    }

    return currentSequence;
}

char getIthCharacter(const std::string& compressed, int i) {
    std::stack<int> counts;
    std::stack<std::string> sequences;
    std::string currentSequence;
    int currentCount = 0;
    size_t position = 0;

    while (position < compressed.length()) {
        char c = compressed[position];
        if (std::isdigit(c)) {
            currentCount = currentCount * 10 + (c - '0');
        } else if (c == '(') {
            sequences.push(currentSequence);
            counts.push(currentCount);
            currentSequence.clear();
            currentCount = 0;
        } else if (c == ')') {
            std::string repeated = sequences.top() + std::string(currentCount, currentSequence);
            sequences.pop();
            currentCount = counts.top();
            counts.pop();
            currentSequence = repeated;
            position++;
            continue;
        } else {
            currentSequence += c;
        }

        if (currentSequence.length() > i) {
            return currentSequence[i];
        }

        position++;
    }

    return '0';
}

int main() {
    std::string s;
    int i;
    while (std::cin >> s >> i && !(s == "0" && i == 0)) {
        if (s.empty()) {
            std::cout << '0' << std::endl;
        } else {
            std::cout << getIthCharacter(s, i) << std::endl;
        }
    }
    return 0;
}
