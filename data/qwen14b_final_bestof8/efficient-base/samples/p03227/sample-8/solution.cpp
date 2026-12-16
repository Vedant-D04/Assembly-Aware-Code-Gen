#include <iostream>
#include <cstdio>

int main() {
    char S[4];
    std::scanf("%3s", S);
    int len = 0;
    while (S[len] != '\0') {
        ++len;
    }
    if (len == 3) {
        std::printf("%c%c%c\n", S[2], S[1], S[0]);
    } else {
        std::printf("%c%c\n", S[0], S[1]);
    }
    return 0;
}
