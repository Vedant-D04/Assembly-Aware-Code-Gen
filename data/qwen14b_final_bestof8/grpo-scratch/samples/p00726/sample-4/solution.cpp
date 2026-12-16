#include <iostream>
#include <string>
#include <stack>
#include <tuple>

std::string expand(const std::string& compressed, int& i) {
    std::string result;
    std::stack<std::tuple<int, std::string>> stack;
    int num = 0;
    
    for (size_t j = 0; j < compressed.size(); ++j) {
        if (isdigit(compressed[j])) {
            num = num * 10 + (compressed[j] - '0');
        } else if (compressed[j] == '(') {
            stack.emplace(num, result);
            num = 0;
            result.clear();
        } else if (compressed[j] == ')') {
            std::string current = result;
            result.clear();
            auto [repeat, prev] = stack.top();
            stack.pop();
            for (int k = 0; k < repeat; ++k) {
                result += current;
            }
        } else {
            result += compressed[j];
        }
        
        if (i < result.size()) {
            return std::string(1, result[i]);
        }
        i -= result.size();
    }
    
    return "0";
}

int main() {
    std::string compressed;
    int i;
    
    while (std::cin >> compressed >> i) {
        if (compressed == "0" && i == 0) break;
        std::cout << expand(compressed, i) << std::endl;
    }
    
    return 0;
}
