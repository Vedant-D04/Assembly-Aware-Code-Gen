#include <cstdio>
#include <cstring>
char s[1005][10], t[10];
int n, m;
int f(char *s){
    int i = 0, j, k;
    while(s[i]){
        j = i;
        k = i + 1;
        if(s[j] >= '0' && s[j] <= '9'){
            while(s[k] >= '0' && s[k] <= '9') ++k;
            printf("%d ", atoi(s + j));
            i = k;
        } else {
            while(s[k] >= '0' && s[k] <= '9') ++k;
            while(j < k) putchar(s[j++]);
            putchar(' ');
            i = k;
        }
    }
    puts("");
}
int main(){
    scanf("%d", &n);
    scanf("%s", s[n]);
    for(int i = 0; i < n; ++i)
        scanf("%s", s[i]);
    //f(s[n]);
    for(int i = 0; i < n; ++i){
        int flag = 0;
        for(int j = 0; s[n][j] || s[i][j]; ++j){
            if(!s[n][j] || !s[i][j]){
                flag = 1;
                break;
            }
            if(isdigit(s[n][j]) && isdigit(s[i][j])){
                int k = j;
                while(isdigit(s[n][k])) ++k;
                int l = j;
                while(isdigit(s[i][l])) ++l;
                int x = atoi(s[n] + j), y = atoi(s[i] + j);
                if(x != y){
                    if(x < y) puts("-");
                    else puts("+");
                    flag = 1;
                    break;
                }
                j = k - 1;
            } else if(isdigit(s[n][j]) || isdigit(s[i][j])){
                if(isdigit(s[n][j])) puts("+");
                else puts("-");
                flag = 1;
                break;
            } else if(s[n][j] != s[i][j]){
                if(s[n][j] < s[i][j]) puts("-");
                else puts("+");
                flag = 1;
                break;
            }
        }
        if(!flag) puts("+");
    }
    return 0;
}
