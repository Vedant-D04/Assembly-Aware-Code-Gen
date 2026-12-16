#include <cstdio>
#include <cctype>

int main() {
    char s[20];
    std::scanf("%19s", s);

    for (char *p = s; *p; ++p) {
        if (*p == ',') {
            *p = ' ';
        }
    }

    std::printf("%s\n", s);
    return 0;
}
