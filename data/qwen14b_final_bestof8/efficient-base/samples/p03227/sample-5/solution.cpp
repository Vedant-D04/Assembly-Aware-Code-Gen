#include <cstdio>
#include <cstring>

int main() {
    char S[4];
    scanf("%s", S);
    int len = strlen(S);
    if (len == 3) {
        std::swap(S[0], S[2]);
    }
    printf("%s\n", S);
    return 0;
}
