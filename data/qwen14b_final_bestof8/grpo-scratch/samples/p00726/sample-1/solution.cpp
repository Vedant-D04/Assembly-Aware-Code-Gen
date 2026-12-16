#include <iostream>
#include <string>
#include <stack>
#include <sstream>

std::string decompress(const std::string& s) {
    std::stack<std::pair<int, std::string>> stack;
    std::string result;
    int num = 0;
    
    for (char ch : s) {
        if (isdigit(ch)) {
            num = num * 10 + (ch - '0');
        } else if (ch == '(') {
            stack.push({num, result});
            num = 0;
            result.clear();
        } else if (ch == ')') {
            std::string current = result;
            for (int i = 1; i < stack.top().first; ++i) {
                result += current;
            }
            result = stack.top().second + result;
            stack.pop();
        } else {
            result += ch;
        }
    }
    
    return result;
}

int main() {
    std::string s;
    int i;
    
    while (std::cin >> s >> i) {
        if (s == "0" && i == 0) break;
        
        std::string decompressed = decompress(s);
        
        if (i >= decompressed.size()) {
            std::cout << "0" << std::endl;
        } else {
            std::cout << decompressed[i] << std::endl;
        }
    }
    
    return 0;
}
