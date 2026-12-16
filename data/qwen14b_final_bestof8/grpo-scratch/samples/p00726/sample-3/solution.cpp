#include <iostream>
#include <string>
#include <stack>
#include <vector>

std::string expand(const std::string& s) {
    std::stack<std::pair<int, std::string>> st;
    std::string current;
    int num = 0;
    
    for (char c : s) {
        if (isdigit(c)) {
            num = num * 10 + (c - '0');
        } else if (c == '(') {
            st.push({num, current});
            current.clear();
            num = 0;
        } else if (c == ')') {
            std::string repeated = current;
            for (int i = 1; i < st.top().first; ++i) {
                repeated += current;
            }
            current = st.top().second + repeated;
            st.pop();
        } else {
            current += c;
        }
    }
    return current;
}

int main() {
    std::string s;
    int i;
    
    while (true) {
        std::cin >> s >> i;
        if (s == "0" && i == 0) break;
        
        std::string expanded = expand(s);
        if (i >= expanded.size()) {
            std::cout << "0\n";
        } else {
            std::cout << expanded[i] << "\n";
        }
    }
    
    return 0;
}
