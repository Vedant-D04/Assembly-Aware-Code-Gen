#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    bool result = (s[0] == s.back()) ^ (s.length() % 2);
    std::cout << (result ? "First" : "Second") << std::endl;
    return 0;
}
