#include <cstdio>
#include <cstring>

int n;
char a[37][3];

void bubble_sort(char c[][3], char t[][3]) {
    int i, j;
    for(i=1; i<=n; i++) strcpy(t[i], c[i]);
    for(i=1; i<=n; i++)
        for(j=n; j>i; j--)
            if(t[j][1]<t[j-1][1] || (t[j][1]==t[j-1][1] && strcmp(t[j],t[j-1])>0)) {
                char tmp[3];
                strcpy(tmp, t[j]);
                strcpy(t[j], t[j-1]);
                strcpy(t[j-1], tmp);
            }
}

void selection_sort(char c[][3], char t[][3]) {
    int i, j, mini;
    for(i=1; i<=n; i++) strcpy(t[i], c[i]);
    for(i=1; i<=n; i++) {
        mini=i;
        for(j=i+1; j<=n; j++)
            if(t[j][1]<t[mini][1]) mini=j;
        char tmp[3];
        strcpy(tmp, t[i]);
        strcpy(t[i], t[mini]);
        strcpy(t[mini], tmp);
    }
}

int main() {
    int i;
    scanf("%d", &n);
    for(i=1; i<=n; i++) scanf("%s", a[i]);
    char b[37][3];
    bubble_sort(a, b);
    for(i=1; i<=n; i++) printf("%s%c", b[i], i==n?'\n':' ');
    int flag=1;
    for(i=1; i<=n; i++)
        if(strcmp(b[i], a[i])!=0) {
            flag=0;
            break;
        }
    if(flag) printf("Stable\n");
    else printf("Not stable\n");
    char s[37][3];
    selection_sort(a, s);
    for(i=1; i<=n; i++) printf("%s%c", s[i], i==n?'\n':' ');
    flag=1;
    for(i=1; i<=n; i++)
        if(strcmp(s[i], a[i])!=0) {
            flag=0;
            break;
        }
    if(flag) printf("Stable\n");
    else printf("Not stable\n");
    return 0;
}
