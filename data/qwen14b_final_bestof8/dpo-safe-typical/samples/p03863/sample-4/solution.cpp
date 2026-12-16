#include <cstdio>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    printf("%s\n", ((s[0] == s[s.length() - 1]) ^ (s.length() % 2)) ? "First" : "Second");
    return 0;
}
