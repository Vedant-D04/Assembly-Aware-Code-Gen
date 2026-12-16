#include <iostream>
#include <cstdio>

int main() {
    char S[4];
    std::scanf("%s", S);
    
    int len = 0;
    while (S[len] != '\0') {
        ++len;
    }
    
    if (len == 2) {
        std::printf("%s\n", S);
    } else if (len == 3) {
        std::printf("%c%c%c\n", S[2], S[1], S[0]);
    }
    
    return 0;
}
