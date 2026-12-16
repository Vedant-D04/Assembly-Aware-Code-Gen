#include<stdio.h>
int main(){
    char str[20];
    scanf("%s",str);
    int len = strlen(str);
    for(int i=0;i<len;i++){
        if(str[i]==',')
            printf(" ");
        else
            printf("%c",str[i]);
    }
}
