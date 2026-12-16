#include <cstdio>
#include <cstring>
#include <cstdlib>

const int maxn = 1000;

char s[maxn][10];
int n;

int compare(char *s1, char *s2) {
    while(*s1 && *s2) {
        if(isdigit(*s1) && isdigit(*s2)) {
            int num1 = 0, num2 = 0;
            while(isdigit(*s1)) {
                num1 = num1 * 10 + *s1 - '0';
                s1++;
            }
            while(isdigit(*s2)) {
                num2 = num2 * 10 + *s2 - '0';
                s2++;
            }
            if(num1 != num2) return num1 - num2;
        } else {
            if(*s1 != *s2) return *s1 - *s2;
            s1++;
            s2++;
        }
    }
    return strlen(s2) - strlen(s1);
}

int main() {
    scanf("%d", &n);
    for(int i = 0; i <= n; i++) scanf("%s", s[i]);
    for(int i = 1; i <= n; i++) {
        if(compare(s[i], s[0]) < 0) printf("-");
        else printf("+");
        printf("\n");
    }
    return 0;
}
