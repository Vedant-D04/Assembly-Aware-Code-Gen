#include <iostream>
#include <cstdio>

int main() {
    char S[4];
    std::scanf("%3s", S);
    int len = strlen(S);
    if (len == 3) {
        std::printf("%c%c%c\n", S[2], S[1], S[0]);
    } else {
        std::printf("%s\n", S);
    }
    return 0;
}
