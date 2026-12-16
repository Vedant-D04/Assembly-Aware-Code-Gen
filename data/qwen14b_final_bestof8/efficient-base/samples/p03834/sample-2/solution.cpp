#include <cstdio>

int main() {
    char s[20];
    std::scanf("%19s", s);
    s[5] = ' ';
    s[13] = ' ';
    std::printf("%s\n", s);
    return 0;
}
