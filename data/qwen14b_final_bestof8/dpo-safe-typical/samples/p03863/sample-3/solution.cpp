#include <cstdio>
int main() {
    char s[100001];
    scanf("%s", s);
    int len = strlen(s);
    printf("%s\n", (s[0] == s[len-1]) ^ (len % 2) ? "First" : "Second");
    return 0;
}
