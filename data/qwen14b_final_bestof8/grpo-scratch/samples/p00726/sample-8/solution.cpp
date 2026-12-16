#include <iostream>
#include <string>
#include <stack>
#include <tuple>

std::string decompress(const std::string& s) {
    std::string result;
    std::stack<std::tuple<int, int, std::string>> stack;
    int num = 0;
    bool inNumber = false;

    for (size_t i = 0; i < s.size(); ++i) {
        if (isdigit(s[i])) {
            num = num * 10 + (s[i] - '0');
            inNumber = true;
        } else if (s[i] == '(') {
            if (inNumber) {
                stack.push(std::make_tuple(num, result.size(), ""));
                num = 0;
                inNumber = false;
            }
        } else if (s[i] == ')') {
            auto [repeat, start, subseq] = stack.top();
            stack.pop();
            for (int j = 0; j < repeat; ++j) {
                subseq += result.substr(start);
            }
            result = result.substr(0, start) + subseq;
        } else {
            result += s[i];
        }
    }

    return result;
}

int main() {
    std::string s;
    int i;
    while (std::cin >> s >> i && !(s == "0" && i == 0)) {
        std::string decompressed = decompress(s);
        if (i >= decompressed.size()) {
            std::cout << "0\n";
        } else {
            std::cout << decompressed[i] << "\n";
        }
    }
    return 0;
}
