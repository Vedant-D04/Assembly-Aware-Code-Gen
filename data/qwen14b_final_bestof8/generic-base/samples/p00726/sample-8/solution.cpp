#include <iostream>
#include <string>
#include <cctype>

std::string decompress(const std::string& s, int i) {
    std::string result;
    int pos = 0;
    while (pos < s.size() && i >= 0) {
        if (isdigit(s[pos])) {
            int num = 0;
            while (pos < s.size() && isdigit(s[pos])) {
                num = num * 10 + (s[pos] - '0');
                ++pos;
            }
            if (s[pos] == '(') {
                int open = 1;
                int start = pos + 1;
                ++pos;
                while (pos < s.size() && open > 0) {
                    if (s[pos] == '(') ++open;
                    else if (s[pos] == ')') --open;
                    ++pos;
                }
                std::string sub = decompress(s.substr(start, pos - start - 1), i);
                if (sub.empty()) return "0";
                for (int j = 0; j < num && i >= 0; ++j) {
                    if (i < sub.size()) {
                        return std::string(1, sub[i]);
                    }
                    i -= sub.size();
                }
            } else {
                char c = s[pos];
                if (i < num) {
                    return std::string(1, c);
                }
                i -= num;
                ++pos;
            }
        } else {
            if (i == 0) {
                return std::string(1, s[pos]);
            }
            --i;
            ++pos;
        }
    }
    return "0";
}

int main() {
    std::string s;
    int i;
    while (std::cin >> s >> i && !(s == "0" && i == 0)) {
        std::cout << decompress(s, i) << std::endl;
    }
    return 0;
}
