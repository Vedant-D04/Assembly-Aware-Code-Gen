#include <cstdio>
#include <cstring>

int main() {
    char s[20];
    std::scanf("%19s", s);
    s[5] = ' ';
    s[14] = ' ';
    std::printf("%s\n", s);
    return 0;
}
