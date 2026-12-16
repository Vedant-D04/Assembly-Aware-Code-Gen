#include <stdio.h>
int main()
{
    char s[20];
    scanf("%s", s);
    int len = strlen(s);
    for (int i = 0; i < len; i++) {
        if (s[i] == ',') {
            s[i] = ' ';
        }
    }
    printf("%s\n", s);
    return 0;
}
