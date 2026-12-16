#include <iostream>
#include <cstdio>

int main() {
    char s[4];
    std::scanf("%3s", s);
    int len = strlen(s);
    if (len == 3) {
        std::printf("%c%c%c\n", s[2], s[1], s[0]);
    } else {
        std::printf("%s\n", s);
    }
    return 0;
}
