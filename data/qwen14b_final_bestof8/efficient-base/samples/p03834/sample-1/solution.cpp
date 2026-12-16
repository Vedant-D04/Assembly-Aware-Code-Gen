#include <cstdio>

int main() {
    char s[20];
    scanf("%19s", s);
    s[5] = ' ';
    s[13] = ' ';
    printf("%s\n", s);
    return 0;
}
