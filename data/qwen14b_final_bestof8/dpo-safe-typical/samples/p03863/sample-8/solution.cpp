#include <cstdio>
#include <string>

int main() {
    std::string s;
    std::scanf("%s", &s[0]);
    char c0 = s[0];
    char cn = s[s.length() - 1];
    bool is_first = (c0 != cn) ^ (s.length() % 2);
    printf("%s\n", is_first ? "First" : "Second");
    return 0;
}
