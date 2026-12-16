#include <stdio.h>
int main(){
    char s[11],t[11],u[11];
    int a,b;
    scanf("%s%s",s,t);
    scanf("%d%d",&a,&b);
    scanf("%s",u);
    if(strcmp(s,u)==0)printf("%d %d\n",a-1,b);
    else printf("%d %d\n",a,b-1);
}
