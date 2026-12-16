#include <cstdio>
#include <cstring>

const int MAXN = 1000000 + 10;
char s[MAXN];

int main() {
    while (scanf("%s", s) != EOF && s[0] != '0') {
        int i;
        scanf("%d", &i);
        int len = strlen(s);
        int pos = 0;
        int repeat = 0;
        int num = 0;
        bool flag = false;
        for (int j = 0; j < len; j++) {
            if (s[j] >= '0' && s[j] <= '9') {
                num = num * 10 + s[j] - '0';
            } else if (s[j] == '(') {
                flag = true;
            } else if (s[j] == ')') {
                flag = false;
            } else {
                if (!flag) {
                    if (pos == i) {
                        printf("%c\n", s[j]);
                        break;
                    }
                    pos++;
                } else {
                    repeat++;
                    if (pos == i) {
                        printf("%c\n", s[j]);
                        break;
                    }
                    pos++;
                }
            }
        }
        if (pos <= i) {
            printf("0\n");
        }
    }
    return 0;
}
