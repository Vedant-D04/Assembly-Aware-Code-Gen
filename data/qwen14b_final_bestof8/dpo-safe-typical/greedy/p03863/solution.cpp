#include <cstdio>

int main() {
    char s[100001];
    scanf("%s", s);
    puts(((s[0] == s[strlen(s) - 1]) ^ (strlen(s) % 2)) ? "First" : "Second");
    return 0;
}
